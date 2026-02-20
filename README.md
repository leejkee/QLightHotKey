# WinGlobalShortcut

> A lightweight Qt6-based global hotkey registration library for Windows (C++17)

[简体中文](README.zh.md)

## Features

- Single-header library, easy to integrate
- Uses Qt6's native event filter for robust hotkey handling
- Supports modifier keys (Ctrl, Shift, Alt, Win) and common keys (A-Z, 0-9, F1-F24, Space, Esc, Enter)
- Automatic hotkey unregistration on destruction
- Thread-safe singleton pattern

## Requirements

- Qt6 (Core, Gui)
- C++17 compiler
- Windows OS (uses Windows API `RegisterHotKey`/`UnregisterHotKey`)

## Qt Configuration

This library requires Qt6 (Core and Gui modules). You need to configure your build system to find Qt6. Here are common approaches:

### Using CMake Presets (Recommended)

Create a `cmakePresets.json` file in your project root for automatic Qt6 configuration (or copy `cmakePresets.example.json` from this repository):

```json
{
  "version": 3,
  "configurePresets": [
    {
      "name": "windows-base",
      "description": "Default build using Ninja generator",
      "generator": "Ninja",
      "hidden": true,
      "cacheVariables": {
        "CMAKE_PREFIX_PATH": "C:/Qt/6.8.2/mingw_64",
        "CMAKE_CXX_COMPILER": "C:\\Qt\\Tools\\mingw1310_64\\bin\\g++.exe",
        "CMAKE_MAKE_PROGRAM": "C:\\Qt\\Tools\\Ninja\\ninja.exe"
      },
      "environment": {
        "PATH": "C:\\Qt\\6.8.2\\mingw_64\\bin;$penv{PATH}"
      },
      "condition": {
        "type": "equals",
        "lhs": "${hostSystemName}",
        "rhs": "Windows"
      }
    },
    {
      "name": "windows-debug",
      "inherits": "windows-base",
      "displayName": "Windows Debug",
      "description": "Debug build for Windows",
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Debug"
      }
    }
  ]
}
```

**Note**: Adjust the paths to match your Qt installation.

### Manual CMake Configuration

Pass Qt6 path during configuration:

```bash
cmake -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.8.2/mingw_64"
```

Or set `CMAKE_PREFIX_PATH` environment variable.

## Installation

### Using CMake FetchContent

Add to your `CMakeLists.txt`:

```cmake
include(FetchContent)
FetchContent_Declare(
    WinGlobalShortcut
    GIT_REPOSITORY https://github.com/yourusername/WinGlobalShortcut.git
    GIT_TAG        v1.0.0
)
FetchContent_MakeAvailable(WinGlobalShortcut)

target_link_libraries(your_target PRIVATE WinGlobalShortcut::WinGlobalShortcut)
```

### Manual Integration

Simply copy `WinGlobalShortcut.hpp` to your project and ensure Qt6 is linked.

## Usage Example

Here's a complete example using the library in a Qt application:

```cpp
#include <QApplication>
#include <QPushButton>
#include <QMessageBox>
#include "WinGlobalShortcut.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Register Ctrl+Shift+A hotkey
    int id1 = WinGlobalShortcut::instance().registerShortcut(
        Qt::ControlModifier | Qt::ShiftModifier,
        Qt::Key_A,
        []() {
            QMessageBox::information(nullptr, "Hotkey", "Ctrl+Shift+A pressed!");
        }
    );

    // Register Alt+Space hotkey
    int id2 = WinGlobalShortcut::instance().registerShortcut(
        Qt::AltModifier,
        Qt::Key_Space,
        []() {
            QMessageBox::information(nullptr, "Hotkey", "Alt+Space pressed!");
        }
    );

    // Register F12 hotkey
    int id3 = WinGlobalShortcut::instance().registerShortcut(
        Qt::NoModifier,
        Qt::Key_F12,
        []() {
            QMessageBox::information(nullptr, "Hotkey", "F12 pressed!");
        }
    );

    // Create a simple UI to keep the app running
    QPushButton button("Press Ctrl+Shift+A, Alt+Space, or F12 to test hotkeys.\nClick to exit.");
    QObject::connect(&button, &QPushButton::clicked, &app, &QApplication::quit);
    button.show();

    int result = app.exec();

    // Hotkeys are automatically unregistered when WinGlobalShortcut is destroyed
    // You can also manually unregister:
    // WinGlobalShortcut::instance().unregisterShortcut(id1);
    
    return result;
}
```

## API Reference

### `WinGlobalShortcut::instance()`

Returns the singleton instance of `WinGlobalShortcut`.

### `int registerShortcut(Qt::KeyboardModifiers mods, Qt::Key key, std::function<void()> callback)`

Registers a global hotkey.

- `mods`: Modifier keys combination (e.g., `Qt::ControlModifier | Qt::ShiftModifier`)
- `key`: The key to register (supported: A-Z, 0-9, F1-F24, Space, Escape, Return/Enter)
- `callback`: Function to call when the hotkey is pressed
- Returns: Hotkey ID (≥1000) on success, -1 on failure

### `void unregisterShortcut(int id)`

Unregisters a previously registered hotkey.

- `id`: Hotkey ID returned by `registerShortcut`

## Notes

- Hotkey IDs start from 1000 to avoid conflicts with system hotkeys.
- The library uses `MOD_NOREPEAT` flag to prevent repeated firing when the key is held down.
- Only one callback per hotkey is supported.
- The library automatically installs a native event filter on the QApplication instance. Ensure `qApp` exists before using hotkeys (i.e., after `QApplication` construction).

## Building from Source

```bash
mkdir build
cd build
cmake .. -DCMAKE_PREFIX_PATH=<path_to_qt6>
cmake --build .
```

## License

MIT License. See [LICENSE](LICENSE) file (to be added).

## Contributing

Pull requests and issues are welcome.