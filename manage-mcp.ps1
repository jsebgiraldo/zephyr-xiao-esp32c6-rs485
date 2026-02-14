#!/usr/bin/env pwsh
# Quick commands to manage and use the MCP Zephyr Server

param(
    [Parameter(Position=0)]
    [ValidateSet("build", "rebuild", "test", "install", "info")]
    [string]$Action = "info"
)

$MCP_DIR = "C:\Users\User\Documents\MCP\mcp-zephyr-server"

switch ($Action) {
    "build" {
        Write-Host "Building MCP Zephyr Server..." -ForegroundColor Cyan
        Push-Location $MCP_DIR
        npm run build
        Pop-Location
    }
    "rebuild" {
        Write-Host "Rebuilding MCP Zephyr Server..." -ForegroundColor Cyan
        Push-Location $MCP_DIR
        Remove-Item -Recurse -Force node_modules -ErrorAction SilentlyContinue
        Remove-Item -Recurse -Force dist -ErrorAction SilentlyContinue
        npm install
        Pop-Location
    }
    "test" {
        Write-Host "Testing MCP Zephyr Server..." -ForegroundColor Cyan
        Push-Location $MCP_DIR
        .\test.ps1
        Pop-Location
    }
    "install" {
        Write-Host "Installing dependencies..." -ForegroundColor Cyan
        Push-Location $MCP_DIR
        npm install
        Pop-Location
    }
    "info" {
        Write-Host "`n=== MCP Zephyr Server Info ===" -ForegroundColor Green
        Write-Host "Location: $MCP_DIR"
        Write-Host "`nAvailable commands:"
        Write-Host "  .\manage-mcp.ps1 build    - Build the server"
        Write-Host "  .\manage-mcp.ps1 rebuild  - Clean rebuild"
        Write-Host "  .\manage-mcp.ps1 test     - Test the server"
        Write-Host "  .\manage-mcp.ps1 install  - Install dependencies"
        Write-Host "  .\manage-mcp.ps1 info     - Show this info"
        Write-Host "`nStatus:"
        if (Test-Path "$MCP_DIR\dist\index.js") {
            Write-Host "  ✅ Server is compiled and ready" -ForegroundColor Green
        } else {
            Write-Host "  ❌ Server not compiled. Run: .\manage-mcp.ps1 build" -ForegroundColor Red
        }
        if (Test-Path "$MCP_DIR\node_modules") {
            Write-Host "  ✅ Dependencies installed" -ForegroundColor Green
        } else {
            Write-Host "  ❌ Dependencies not installed. Run: .\manage-mcp.ps1 install" -ForegroundColor Red
        }
    }
}
