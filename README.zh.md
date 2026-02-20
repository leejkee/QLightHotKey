# WinGlobalShortcut

> 基于 Qt6 的轻量级 Windows 全局快捷键注册库（C++17）

[English](README.md)

## 特性

- 单头文件库，易于集成
- 使用 Qt6 原生事件过滤器，稳定可靠
- 支持修饰键（Ctrl、Shift、Alt、Win）和常用键（A-Z、0-9、F1-F24、空格、Esc、回车）
- 析构时自动注销快捷键
- 线程安全的单例模式

## 系统要求

- Qt6（Core、Gui 模块）
- C++17 编译器
- Windows 操作系统（使用 Windows API `RegisterHotKey`/`UnregisterHotKey`）

## Qt 配置

本库需要 Qt6（Core 和 Gui 模块）。你需要配置构建系统以找到 Qt6。以下是常用方法：

### 使用 CMake Presets（推荐）

在项目根目录创建 `cmakePresets.json` 文件以自动配置 Qt6（或复制本仓库中的 `cmakePresets.example.json`）：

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

**注意**：请根据你的 Qt 安装路径调整上述路径。

### 手动 CMake 配置

在配置时传递 Qt6 路径：

```bash
cmake -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.8.2/mingw_64"
```

或设置 `CMAKE_PREFIX_PATH` 环境变量。

## 安装

### 使用 CMake FetchContent

在 `CMakeLists.txt` 中添加：

```cmake
include(FetchContent)
FetchContent_Declare(
    WinGlobalShortcut
    GIT_REPOSITORY https://github.com/yourusername/WinGlobalShortcut.git
    GIT_TAG        v1.0.0
)
FetchContent_MakeAvailable(WinGlobalShortcut)

target_link_libraries(你的目标 PRIVATE WinGlobalShortcut::WinGlobalShortcut)
```

### 手动集成

只需将 `WinGlobalShortcut.hpp` 复制到你的项目，并确保链接了 Qt6。

## 使用示例

以下是一个在 Qt 应用程序中使用该库的完整示例：

```cpp
#include <QApplication>
#include <QPushButton>
#include <QMessageBox>
#include "WinGlobalShortcut.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // 注册 Ctrl+Shift+A 快捷键
    int id1 = WinGlobalShortcut::instance().registerShortcut(
        Qt::ControlModifier | Qt::ShiftModifier,
        Qt::Key_A,
        []() {
            QMessageBox::information(nullptr, "快捷键", "按下了 Ctrl+Shift+A！");
        }
    );

    // 注册 Alt+Space 快捷键
    int id2 = WinGlobalShortcut::instance().registerShortcut(
        Qt::AltModifier,
        Qt::Key_Space,
        []() {
            QMessageBox::information(nullptr, "快捷键", "按下了 Alt+Space！");
        }
    );

    // 注册 F12 快捷键
    int id3 = WinGlobalShortcut::instance().registerShortcut(
        Qt::NoModifier,
        Qt::Key_F12,
        []() {
            QMessageBox::information(nullptr, "快捷键", "按下了 F12！");
        }
    );

    // 创建一个简单的 UI 以保持应用程序运行
    QPushButton button("按下 Ctrl+Shift+A、Alt+Space 或 F12 测试快捷键。\n点击退出。");
    QObject::connect(&button, &QPushButton::clicked, &app, &QApplication::quit);
    button.show();

    int result = app.exec();

    // WinGlobalShortcut 析构时会自动注销快捷键
    // 你也可以手动注销：
    // WinGlobalShortcut::instance().unregisterShortcut(id1);
    
    return result;
}
```

## API 参考

### `WinGlobalShortcut::instance()`

返回 `WinGlobalShortcut` 的单例实例。

### `int registerShortcut(Qt::KeyboardModifiers mods, Qt::Key key, std::function<void()> callback)`

注册一个全局快捷键。

- `mods`：修饰键组合（例如 `Qt::ControlModifier | Qt::ShiftModifier`）
- `key`：要注册的按键（支持：A-Z、0-9、F1-F24、空格、Escape、Return/Enter）
- `callback`：按键按下时调用的函数
- 返回值：成功时返回快捷键 ID（≥1000），失败时返回 -1

### `void unregisterShortcut(int id)`

注销之前注册的快捷键。

- `id`：`registerShortcut` 返回的快捷键 ID

## 注意事项

- 快捷键 ID 从 1000 开始，以避免与系统快捷键冲突。
- 库使用 `MOD_NOREPEAT` 标志防止按键按住时的重复触发。
- 每个快捷键仅支持一个回调函数。
- 库会自动在 QApplication 实例上安装原生事件过滤器。确保使用快捷键前 `qApp` 存在（即 `QApplication` 构造之后）。

## 从源码构建

```bash
mkdir build
cd build
cmake .. -DCMAKE_PREFIX_PATH=<Qt6 安装路径>
cmake --build .
```

## 许可证

MIT 许可证。详见 [LICENSE](LICENSE) 文件（待添加）。

## 贡献

欢迎提交 Pull Request 和 Issue。