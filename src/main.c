#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)

#if DT_NODE_HAS_STATUS(LED0_NODE, okay)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
#endif

int main(void)
{
    printk("DLMS-COSEM app init\n");
    int counter = 0;

#if DT_NODE_HAS_STATUS(LED0_NODE, okay)
    if (!gpio_is_ready_dt(&led)) {
        printk("LED device not ready\n");
    } else {
        gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    }
#else
    printk("No led0 alias in devicetree\n");
#endif

    while (1) {
        printk("DLMS-COSEM heartbeat %d\n", counter++);
#if DT_NODE_HAS_STATUS(LED0_NODE, okay)
        gpio_pin_toggle_dt(&led);
#endif
        k_sleep(K_SECONDS(1));
    }

    return 0;
}
