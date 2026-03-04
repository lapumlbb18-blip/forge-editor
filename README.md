# FORGE Editor

**FORGE** es un editor de assets y escenas 3D/2D basado en Raylib, con Dear ImGui como framework de UI. Orientado a desarrolladores indie y studios pequeños que necesitan una herramienta potente, liviana y portable.

![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20Android-blue)
![License](https://img.shields.io/badge/license-MIT-green)

## Características

- 🎨 **GPU-First Rendering** - Todo el renderizado pasa por la GPU
- 🔧 **Modularidad Extrema** - Cada sistema es un módulo independiente
- 🌐 **Portabilidad Real** - Windows, Linux, Android con un solo codebase
- 🎮 **Basado en Raylib** - Motor de renderizado ligero y eficiente
- 🖼️ **Dear ImGui UI** - Interfaz moderna y personalizable
- 📦 **ECS Ligero** - Sistema de entidades y componentes propio

## Stack Tecnológico

### Core
- **Raylib 5.5** - Ventana, input, OpenGL context, rendering
- **Dear ImGui (docking)** - Framework de UI
- **rlImGui** - Backend de ImGui para Raylib
- **ImGuizmo** - Gizmos 3D para transformación

### Física
- **Jolt Physics** - Física 3D de alto rendimiento
- **Box2D** - Física 2D

### Scripting
- **LuaJIT 2.1** - Scripting de usuario
- **sol3** - Binding C++ ↔ Lua

### Audio
- **SoLoud** - Audio engine 3D positional

### Assets
- **cgltf** - Parser glTF 2.0 / GLB
- **stb_image** - Carga de texturas
- **tinyobjloader** - Importación OBJ
- **meshoptimizer** - Optimización de meshes

## Estructura del Proyecto

```
forge-editor/
├── CMakeLists.txt           # Configuración principal de CMake
├── CMakePresets.json        # Presets de build
├── README.md
├── .github/
│   └── workflows/
│       └── blank.yml        # GitHub Actions CI/CD
├── cmake/
│   ├── Dependencies.cmake   # Gestión de dependencias
│   ├── ForgeAndroid.cmake   # Configuración Android
│   ├── ForgeLinux.cmake     # Configuración Linux
│   └── ForgeWindows.cmake   # Configuración Windows
├── src/
│   ├── main.cpp             # Entry point
│   ├── core/                # Sistemas core
│   │   ├── App.h/cpp        # Aplicación principal
│   │   ├── Window.h/cpp     # Gestión de ventana
│   │   ├── Logger.h/cpp     # Sistema de logging
│   │   ├── Time.h/cpp       # Sistema de tiempo
│   │   └── Platform.h       # Detección de plataforma
│   ├── renderer/            # Sistema de renderizado
│   │   ├── Renderer.h/cpp
│   │   └── shaders/         # Shaders GLSL
│   ├── scene/               # Sistema de escena
│   │   ├── Scene.h/cpp
│   │   ├── Entity.h
│   │   ├── Components.h     # Componentes ECS
│   │   └── SceneSerializer.h/cpp
│   ├── asset/               # Sistema de assets
│   ├── ui/                  # Interfaz de usuario
│   └── platform/            # Código específico por plataforma
│       ├── windows/
│       ├── linux/
│       └── android/
├── assets/                  # Recursos del editor
│   ├── shaders/
│   ├── fonts/
│   ├── textures/
│   └── themes/
└── android/                 # Proyecto Android Studio
```

## Compilación

### Requisitos

- **CMake 3.20+**
- **C++17 compatible compiler**
- **Git**

#### Windows
- Visual Studio 2022 con "Desktop development with C++"

#### Linux
```bash
sudo apt-get install build-essential libgl1-mesa-dev libx11-dev libxrandr-dev libxi-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
```

#### Android
- Android Studio
- Android NDK r25+
- Android SDK Platform 33+

### Pasos de Compilación

#### Desktop (Windows/Linux)

```bash
# Clonar repositorio
git clone https://github.com/lapumlbb18-blip/forge-editor.git
cd forge-editor

# Crear directorio de build
mkdir build && cd build

# Configurar CMake
cmake ..

# Compilar
cmake --build . --config Release

# Ejecutar
./FORGE_Editor          # Linux
./Release/FORGE_Editor.exe  # Windows
```

#### Android

```bash
# Abrir en Android Studio
cd android
# Abrir proyecto en Android Studio
# Build → Build Bundle(s) / APK(s) → Build APK(s)
```

### Usando CMake Presets

```bash
# Listar presets disponibles
cmake --list-presets

# Configurar con preset
cmake --preset=linux-release

# Build con preset
cmake --build --preset=linux-release
```

## Controles

| Tecla | Acción |
|-------|--------|
| `ESC` | Salir |
| `F1` | Ayuda |
| `Ctrl + S` | Guardar escena |
| `Ctrl + O` | Abrir escena |
| `Ctrl + N` | Nueva escena |
| `W, A, S, D` | Mover cámara |
| `Q, E` | Subir/Bajar cámara |
| `Click derecho + arrastrar` | Rotar cámara |
| `Rueda del ratón` | Zoom |

## Roadmap

- [ ] Viewport 3D completo con gizmos
- [ ] Scene Hierarchy panel
- [ ] Inspector panel con editores de componentes
- [ ] Asset Browser
- [ ] Material editor
- [ ] Shader Graph (Node Editor)
- [ ] Timeline y animación
- [ ] Sistema de partículas
- [ ] Audio editor
- [ ] Exportación a formatos comunes
- [ ] Sistema de plugins
- [ ] Hot-reload de assets

## Contribuir

1. Fork el repositorio
2. Crea una rama para tu feature (`git checkout -b feature/AmazingFeature`)
3. Commit tus cambios (`git commit -m 'Add some AmazingFeature'`)
4. Push a la rama (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

## Licencia

Distribuido bajo la licencia MIT. Ver `LICENSE` para más información.

## Agradecimientos

- [Raylib](https://www.raylib.com/) - Motor de renderizado
- [Dear ImGui](https://github.com/ocornut/imgui) - Framework de UI
- [rlImGui](https://github.com/RobLoach/raylib-rlimgui) - Backend ImGui para Raylib
- [ImGuizmo](https://github.com/CedricGuillemet/ImGuizmo) - Gizmos 3D

## Contacto

- **Autor:** lapumlbb18-blip
- **Email:** lapumlbb18@gmail.com
- **Repositorio:** [github.com/lapumlbb18-blip/forge-editor](https://github.com/lapumlbb18-blip/forge-editor)
