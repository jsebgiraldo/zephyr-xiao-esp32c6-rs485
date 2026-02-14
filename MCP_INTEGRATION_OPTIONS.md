# 🔧 Configuración del MCP Zephyr Server

## ⚠️ Importante: El MCP no se ve en VS Code

El MCP server que creamos es **personalizado** y funciona con **Claude Desktop**, no directamente con GitHub Copilot en VS Code.

## 📊 Situación Actual

**GitHub Copilot en VS Code** actualmente **NO** soporta MCP servers personalizados directamente. Los MCP servers disponibles aquí son los del catálogo Docker/MCP oficial.

## ✅ Opciones para Usar el MCP Zephyr Server

### Opción 1: Con Claude Desktop (Recomendado)

1. **Instala Claude Desktop** si no lo tienes

2. **Configura el MCP**:
   ```powershell
   # Ubicación del archivo de configuración
   $config = "$env:APPDATA\Claude\claude_desktop_config.json"
   ```

3. **Agrega esta configuración**:
   ```json
   {
     "mcpServers": {
       "zephyr": {
         "command": "node",
         "args": [
           "C:\\Users\\User\\Documents\\MCP\\mcp-zephyr-server\\dist\\index.js"
         ]
       }
     }
   }
   ```

4. **Reinicia Claude Desktop**

5. **Usa comandos naturales**:
   - "Compila el proyecto para xiao_esp32c6"
   - "Flashea el firmware"
   - etc.

### Opción 2: Usar VS Code Tasks (Alternativa sin MCP)

En lugar del MCP, podemos crear VS Code Tasks que hagan lo mismo:

**Ventajas:**
- ✅ Funciona nativamente en VS Code
- ✅ Atajos de teclado
- ✅ Integración con terminal
- ✅ No requiere MCP

**Desventajas:**
- ❌ No usa lenguaje natural
- ❌ Requiere selección manual de task

### Opción 3: Crear Extensión de VS Code

Podríamos convertir el MCP en una extensión de VS Code:

**Ventajas:**
- ✅ Totalmente integrado en VS Code
- ✅ Comandos desde Command Palette
- ✅ StatusBar buttons
- ✅ Atajos personalizables

**Desventajas:**
- ❌ Más trabajo de desarrollo
- ❌ Requiere publicación o instalación manual

## 🎯 ¿Qué Prefieres?

1. **Claude Desktop** - Usa el MCP que ya creamos con lenguaje natural
2. **VS Code Tasks** - Comandos rápidos integrados en VS Code
3. **Extensión VS Code** - Integración completa personalizada

## 📝 Comandos Actuales Disponibles (Terminal)

Mientras decides, puedes usar estos comandos en terminal:

```powershell
# Compilar
python -m west build -b xiao_esp32c6

# Flashear
python -m west flash

# Monitor
python -m west espressif monitor

# Clean
python -m west build -t clean

# Pristine
python -m west build -t pristine

# Update
python -m west update
```

## 🔨 Script Helper Actual

He creado estos scripts que puedes usar:

```powershell
# Ver info del MCP
.\manage-mcp.ps1 info

# Setup rápido de Zephyr
. .\setup_zephyr.ps1
```

---

**¿Qué opción prefieres que implementemos?** 🤔
