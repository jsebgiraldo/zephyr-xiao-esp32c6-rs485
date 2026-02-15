#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/net/net_if.h>
#include <zephyr/net/net_mgmt.h>
#include <zephyr/net/wifi_mgmt.h>
#include <zephyr/net/socket.h>

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define LED0_NODE DT_ALIAS(led0)
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PSK "YOUR_WIFI_PASSWORD"
#define TCP_SERVER_PORT 5000

#if DT_NODE_HAS_STATUS(LED0_NODE, okay)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
#endif

K_SEM_DEFINE(wifi_connected_sem, 0, 1);

static struct net_mgmt_event_callback wifi_mgmt_cb;
static struct net_if *wifi_iface;

static bool led_ready;
static bool led_blink_enabled = true;
static bool wifi_connected;

K_THREAD_STACK_DEFINE(tcp_server_stack, 4096);
static struct k_thread tcp_server_thread;

static void wifi_event_handler(struct net_mgmt_event_callback *cb,
                               uint64_t mgmt_event,
                               struct net_if *iface)
{
    ARG_UNUSED(cb);
    ARG_UNUSED(iface);

    if (mgmt_event == NET_EVENT_WIFI_CONNECT_RESULT) {
        const struct wifi_status *status = (const struct wifi_status *)cb->info;

        if (status && status->status == 0) {
            wifi_connected = true;
            printk("WiFi connected to SSID: %s\n", WIFI_SSID);
            k_sem_give(&wifi_connected_sem);
        } else {
            int code = status ? status->status : -1;
            printk("WiFi connection failed (status=%d)\n", code);
        }
    }
}

static int wifi_connect(void)
{
    struct wifi_connect_req_params params = { 0 };
    int ret;

    wifi_iface = net_if_get_default();
    if (!wifi_iface) {
        printk("No default network interface\n");
        return -ENODEV;
    }

    net_mgmt_init_event_callback(&wifi_mgmt_cb,
                                 wifi_event_handler,
                                 NET_EVENT_WIFI_CONNECT_RESULT);
    net_mgmt_add_event_callback(&wifi_mgmt_cb);

    params.ssid = (const uint8_t *)WIFI_SSID;
    params.ssid_length = strlen(WIFI_SSID);
    params.psk = (const uint8_t *)WIFI_PSK;
    params.psk_length = strlen(WIFI_PSK);
    params.security = params.psk_length > 0 ? WIFI_SECURITY_TYPE_PSK : WIFI_SECURITY_TYPE_NONE;
    params.channel = WIFI_CHANNEL_ANY;
    params.timeout = SYS_FOREVER_MS;

    printk("Connecting WiFi SSID: %s\n", WIFI_SSID);
    ret = net_mgmt(NET_REQUEST_WIFI_CONNECT,
                   wifi_iface,
                   &params,
                   sizeof(params));
    if (ret) {
        printk("WiFi connect request failed (%d)\n", ret);
        return ret;
    }

    ret = k_sem_take(&wifi_connected_sem, K_SECONDS(30));
    if (ret) {
        printk("WiFi connect timeout\n");
        return ret;
    }

    return 0;
}

static void handle_command(const char *cmd, char *response, size_t response_len)
{
    if (strcmp(cmd, "PING") == 0) {
        snprintk(response, response_len, "PONG\r\n");
        return;
    }

    if (strcmp(cmd, "STATUS") == 0) {
        snprintk(response,
                 response_len,
                 "wifi=%s led_blink=%s\r\n",
                 wifi_connected ? "connected" : "disconnected",
                 led_blink_enabled ? "on" : "off");
        return;
    }

    if (strcmp(cmd, "LED ON") == 0) {
        if (led_ready) {
            gpio_pin_set_dt(&led, 1);
            led_blink_enabled = false;
            snprintk(response, response_len, "OK LED ON\r\n");
        } else {
            snprintk(response, response_len, "ERR LED NOT READY\r\n");
        }
        return;
    }

    if (strcmp(cmd, "LED OFF") == 0) {
        if (led_ready) {
            gpio_pin_set_dt(&led, 0);
            led_blink_enabled = false;
            snprintk(response, response_len, "OK LED OFF\r\n");
        } else {
            snprintk(response, response_len, "ERR LED NOT READY\r\n");
        }
        return;
    }

    if (strcmp(cmd, "LED BLINK") == 0) {
        led_blink_enabled = true;
        snprintk(response, response_len, "OK LED BLINK\r\n");
        return;
    }

    snprintk(response,
             response_len,
             "ERR UNKNOWN CMD. Use: PING | STATUS | LED ON | LED OFF | LED BLINK\r\n");
}

static void tcp_server(void *arg1, void *arg2, void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    int server_fd;
    struct sockaddr_in bind_addr = { 0 };

    server_fd = zsock_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_fd < 0) {
        printk("TCP socket create failed (%d)\n", errno);
        return;
    }

    bind_addr.sin_family = AF_INET;
    bind_addr.sin_port = htons(TCP_SERVER_PORT);
    bind_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (zsock_bind(server_fd, (struct sockaddr *)&bind_addr, sizeof(bind_addr)) < 0) {
        printk("TCP bind failed (%d)\n", errno);
        zsock_close(server_fd);
        return;
    }

    if (zsock_listen(server_fd, 2) < 0) {
        printk("TCP listen failed (%d)\n", errno);
        zsock_close(server_fd);
        return;
    }

    printk("TCP command server listening on port %d\n", TCP_SERVER_PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        char rx_buf[128];
        char tx_buf[160];
        int client_fd;
        int received;

        client_fd = zsock_accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            k_sleep(K_MSEC(100));
            continue;
        }

        while ((received = zsock_recv(client_fd, rx_buf, sizeof(rx_buf) - 1, 0)) > 0) {
            char *line_end;

            rx_buf[received] = '\0';
            line_end = strpbrk(rx_buf, "\r\n");
            if (line_end) {
                *line_end = '\0';
            }

            handle_command(rx_buf, tx_buf, sizeof(tx_buf));
            zsock_send(client_fd, tx_buf, strlen(tx_buf), 0);
        }

        zsock_close(client_fd);
    }
}

int main(void)
{
    int ret;
    int counter = 0;

    printk("DLMS-COSEM app init\n");

#if DT_NODE_HAS_STATUS(LED0_NODE, okay)
    if (!gpio_is_ready_dt(&led)) {
        printk("LED device not ready\n");
    } else {
        gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
        led_ready = true;
    }
#else
    printk("No led0 alias in devicetree\n");
#endif

    ret = wifi_connect();
    if (ret) {
        printk("Continuing without WiFi (ret=%d)\n", ret);
    }

    k_thread_create(&tcp_server_thread,
                    tcp_server_stack,
                    K_THREAD_STACK_SIZEOF(tcp_server_stack),
                    tcp_server,
                    NULL,
                    NULL,
                    NULL,
                    7,
                    0,
                    K_NO_WAIT);

    while (1) {
        printk("DLMS-COSEM heartbeat %d\n", counter++);
#if DT_NODE_HAS_STATUS(LED0_NODE, okay)
        if (led_ready && led_blink_enabled) {
            gpio_pin_toggle_dt(&led);
        }
#endif
        k_sleep(K_SECONDS(1));
    }

    return 0;
}
