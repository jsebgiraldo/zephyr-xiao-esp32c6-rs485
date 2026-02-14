#!/usr/bin/env pwsh
# Demo: Simular la salida de la herramienta zephyr_info del MCP

Write-Host "`n🔧 Simulando: Muéstrame información del entorno Zephyr" -ForegroundColor Cyan
Write-Host "=" * 60 -ForegroundColor Gray

$workspaceRoot = "C:\Users\User\Documents\FW\ESP32C6-XIAO\DLMS-COSEM"
$zephyrBase = "$workspaceRoot\external\zephyr"
$pythonVenv = "$workspaceRoot\.venv"

# Activar venv y obtener versión de West
. "$pythonVenv\Scripts\Activate.ps1"
$westVersion = python -m west --version 2>&1

Write-Host "`n🔧 Zephyr Environment Information" -ForegroundColor Green
Write-Host ""
Write-Host "Workspace: $workspaceRoot" -ForegroundColor White
Write-Host "Zephyr Base: $zephyrBase" -ForegroundColor White
Write-Host "Python Venv: $pythonVenv" -ForegroundColor White
Write-Host "West Version: $westVersion" -ForegroundColor White

Write-Host "`n✅ Todo detectado correctamente!" -ForegroundColor Green
Write-Host ""
Write-Host "=" * 60 -ForegroundColor Gray
Write-Host "Esta es la salida que obtendrías usando el MCP con:" -ForegroundColor Yellow
Write-Host "  'Muéstrame información del entorno Zephyr'" -ForegroundColor Cyan
Write-Host ""
