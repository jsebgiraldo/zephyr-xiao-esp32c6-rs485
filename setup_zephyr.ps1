# Script de configuración para Zephyr con West
# Ejecutar: . .\setup_zephyr.ps1

Write-Host "Configurando entorno Zephyr..." -ForegroundColor Green

# Activar entorno virtual de Python
& .\.venv\Scripts\Activate.ps1

# Configurar ZEPHYR_BASE
$env:ZEPHYR_BASE = "$PSScriptRoot\external\zephyr"
Write-Host "ZEPHYR_BASE = $env:ZEPHYR_BASE" -ForegroundColor Cyan

# Verificar si Zephyr está presente
if (Test-Path $env:ZEPHYR_BASE) {
    Write-Host "Zephyr encontrado en $env:ZEPHYR_BASE" -ForegroundColor Green
    
    # Agregar variables de entorno de Zephyr
    $zephyrEnv = "$env:ZEPHYR_BASE\zephyr-env.ps1"
    if (Test-Path $zephyrEnv) {
        Write-Host "Cargando zephyr-env.ps1..." -ForegroundColor Cyan
        . $zephyrEnv
    }
} else {
    Write-Host "Advertencia: Zephyr no encontrado. Ejecuta 'west update' primero." -ForegroundColor Yellow
}

# Verificar west
$westVersion = python -m west --version 2>$null
if ($LASTEXITCODE -eq 0) {
    Write-Host "West instalado: $westVersion" -ForegroundColor Green
} else {
    Write-Host "Error: West no encontrado" -ForegroundColor Red
}

# Crear aliases para evitar problemas con Application Control
function west { python -m west $args }
function pip { python -m pip $args }

Write-Host "`nEntorno configurado. Puedes usar:" -ForegroundColor Green
Write-Host "  west build -b xiao_esp32c6" -ForegroundColor White
Write-Host "  west flash" -ForegroundColor White
Write-Host "  west espressif monitor" -ForegroundColor White
Write-Host "  pip install <paquete>" -ForegroundColor White
Write-Host "`nNota: Los comandos 'west' y 'pip' usan 'python -m' automáticamente" -ForegroundColor Yellow
