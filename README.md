# Zephyr ESP32C6 XIAO Demos

Proyecto base para demos con **Seeed XIAO ESP32C6** usando Zephyr.

## Estado actual

- Build y flash validados en `xiao_esp32c6/esp32c6/hpcore`
- App base en `src/main.c` con:
  - `printk` heartbeat
  - Blink de `led0` (si está disponible en devicetree)

## Comandos rápidos

```powershell
. .\setup_zephyr.ps1
python -m west build -b xiao_esp32c6/esp32c6/hpcore --pristine
python -m west flash
python -m west espressif monitor --baud 115200 --port COM10
```

## Estructura

- `src/main.c` App demo activa
- `Zephyr/` Roadmap y catálogo de demos

## Próximos demos

1. Blinky + heartbeat (actual)
2. Botón + LED
3. UART echo
4. Sensor I2C (si hardware disponible)
5. Wi‑Fi scan básico
