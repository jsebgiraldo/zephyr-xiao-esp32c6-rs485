# Demo Plan - ESP32C6 XIAO

## Demo 01 - Blinky + Heartbeat

Objetivo: validar toolchain, flash y monitor serial.

- Estado: ✅ Implementado en `src/main.c`
- Board: `xiao_esp32c6/esp32c6/hpcore`

## Demo 02 - Button -> LED Toggle

Objetivo: GPIO input/output y debounce básico.

## Demo 03 - UART Echo

Objetivo: comunicación serial bidireccional.

## Demo 04 - I2C Sensor Read

Objetivo: lectura periódica de sensor I2C (dependiente de módulo conectado).

## Demo 05 - Wi‑Fi Scan

Objetivo: mostrar APs detectados en serial.

---

## Flujo recomendado

```powershell
. .\setup_zephyr.ps1
python -m west build -b xiao_esp32c6/esp32c6/hpcore --pristine
python -m west flash
python -m west espressif monitor --baud 115200 --port COM10
```
