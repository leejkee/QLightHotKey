// Example usage of WinGlobalShortcut library
// This demonstrates registering multiple global hotkeys and handling their callbacks.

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

    if (id1 == -1) {
        qWarning() << "Failed to register Ctrl+Shift+A hotkey";
    }

    // Register Alt+Space hotkey
    int id2 = WinGlobalShortcut::instance().registerShortcut(
        Qt::AltModifier,
        Qt::Key_Space,
        []() {
            QMessageBox::information(nullptr, "Hotkey", "Alt+Space pressed!");
        }
    );

    if (id2 == -1) {
        qWarning() << "Failed to register Alt+Space hotkey";
    }

    // Register F12 hotkey
    int id3 = WinGlobalShortcut::instance().registerShortcut(
        Qt::NoModifier,
        Qt::Key_F12,
        []() {
            QMessageBox::information(nullptr, "Hotkey", "F12 pressed!");
        }
    );

    if (id3 == -1) {
        qWarning() << "Failed to register F12 hotkey";
    }

    // Create a simple UI to keep the application running
    QPushButton button("Press Ctrl+Shift+A, Alt+Space, or F12 to test hotkeys.\nClick to exit.");
    QObject::connect(&button, &QPushButton::clicked, &app, &QApplication::quit);
    button.resize(400, 200);
    button.show();

    int result = app.exec();

    // Hotkeys are automatically unregistered when WinGlobalShortcut is destroyed.
    // You can also manually unregister if needed:
    // WinGlobalShortcut::instance().unregisterShortcut(id1);
    
    return result;
}