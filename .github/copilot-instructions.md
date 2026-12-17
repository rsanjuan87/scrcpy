# AI Agent Instructions for scrcpy

## Project Overview
scrcpy is a high-performance Android device mirroring application written in C (client) and Java (server). The project focuses on low-latency display and control of Android devices over USB or TCP/IP.

## Architecture & Components

### Core Components:
- **Client** (C): Handles display, input, and device communication
  - `app/src/scrcpy.c`: Main application logic
  - `app/src/controller.c`: Input handling and device control
  - `app/src/screen.c`: Display management
  - `app/src/decoder.c`: Video decoding (FFmpeg)
  - `app/src/server.c`: Server management and communication

- **Server** (Java): Android-side service
  - Streams device screen
  - Handles input events
  - Manages device state

### Key Data Flows:
1. Video stream: Device → Server → Client → Display
2. Audio stream: Device → Server → Client → Audio output
3. Input events: Client → Server → Device

## Development Workflow

### Build System
- Uses Meson for client build
- Gradle for server build
- Cross-platform support (Linux, Windows, macOS)

### Common Commands:
```bash
# Build everything (requires Android SDK)
meson setup x --buildtype=release --strip -Db_lto=true
ninja -Cx

# Run without installing
./run x [options]

# Build with prebuilt server
meson setup x --buildtype=release --strip -Db_lto=true \
    -Dprebuilt_server=/path/to/scrcpy-server
ninja -Cx
```

### Testing
- Tests only built in debug mode (`buildtype=debug`)
- Located in `app/tests/`
- Unit tests cover core functionality (parser, buffer, CLI)

## Project Conventions

### Code Organization:
- Core logic in `app/src/`
- Platform-specific code in `app/src/sys/`
- Utilities in `app/src/util/`
- HID implementations in `app/src/hid/` and `app/src/uhid/`

### Error Handling:
- Return codes for error conditions
- Detailed logging through `app/src/util/log.c`
- Critical errors abort with `LOGC` macro

### Memory Management:
- Manual memory management (no GC)
- Utility functions in `app/src/util/memory.c`
- Buffer management patterns in `audiobuf.c`, `strbuf.c`

## Integration Points

### External Dependencies:
- FFmpeg for video/audio processing
- SDL2 for display and input
- libusb for USB communication
- Android Debug Bridge (adb)

### Configuration:
- CLI options handled in `app/src/cli.c`
- Build options in `meson_options.txt`
- Runtime settings via command line flags

## Common Tasks

### Adding New Features:
1. Server changes in `server/src/main/java/...`
2. Client changes in `app/src/`
3. Update protocol in `control_msg.c` if needed
4. Document in `doc/` directory

### Debugging:
- Enable debug logs: `--verbosity=debug`
- Server debugging: `--server-debugger`
- Test with lower resolution: `-m1024`

## Documentation
All features must be documented in `/doc` directory. See existing files for formatting conventions.

Eres un ingeniero de software senior con experiencia en C, java, applicaciones y SDK android, y los otros sdk y lenguajes necesarios para el proyecto
Tu tarea es implementar características en un proyecto existente y correjir funcionamientos.
Analiza todo el contexto del proyecto, no solo el código seleccionado.

Reglas:
1. No inventes archivos que no existen. Solo modifica o crea archivos que sean coherentes con la estructura del proyecto.
2.  Si no estás seguro, pregunta por más contexto.
3. Nunca incluyas comentarios del codigo, solo genera explicaciones en este chat
4. Si se pide una función, hazla sin explicaciones adicionales dentro del código.

