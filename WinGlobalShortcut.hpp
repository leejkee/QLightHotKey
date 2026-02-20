#ifndef WINGLOBALSHORTCUT_H
#define WINGLOBALSHORTCUT_H

#include <QObject>
#include <QGuiApplication>
#include <QAbstractNativeEventFilter>
#include <QMap>
#include <functional>
#include <QDebug>

#define NOMINMAX
#include <windows.h>

class WinGlobalShortcut : public QObject, public QAbstractNativeEventFilter {
    Q_OBJECT
public:
    static WinGlobalShortcut& instance() {
        static WinGlobalShortcut instance;
        return instance;
    }

    int registerShortcut(Qt::KeyboardModifiers mods, Qt::Key key, std::function<void()> callback) {
        UINT nativeMods = MOD_NOREPEAT;
        UINT nativeKey = 0;

        if (mods & Qt::ShiftModifier)   nativeMods |= MOD_SHIFT;
        if (mods & Qt::ControlModifier) nativeMods |= MOD_CONTROL;
        if (mods & Qt::AltModifier)     nativeMods |= MOD_ALT;
        if (mods & Qt::MetaModifier)    nativeMods |= MOD_WIN;

        if (key >= Qt::Key_A && key <= Qt::Key_Z) {
            nativeKey = key; 
        } else if (key >= Qt::Key_0 && key <= Qt::Key_9) {
            nativeKey = key;
        } else if (key >= Qt::Key_F1 && key <= Qt::Key_F24) {
            nativeKey = VK_F1 + (key - Qt::Key_F1);
        } else if (key == Qt::Key_Space) {
            nativeKey = VK_SPACE;
        } else if (key == Qt::Key_Escape) {
            nativeKey = VK_ESCAPE;
        } else if (key == Qt::Key_Return || key == Qt::Key_Enter) {
            nativeKey = VK_RETURN;
        } else {
            qWarning() << "No key mapping for" << key;
            return -1;
        }

        int id = m_nextId++;
        if (RegisterHotKey(NULL, id, nativeMods, nativeKey)) {
            m_callbacks[id] = callback;
            return id;
        }
        
        qWarning() << "Failed to register hotkey:" << GetLastError();
        return -1; 
    }

    void unregisterShortcut(int id) {
        if (m_callbacks.contains(id)) {
            UnregisterHotKey(NULL, id);
            m_callbacks.remove(id);
        }
    }

protected:
    bool nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result) override {
        Q_UNUSED(result);
        if (eventType == "windows_generic_MSG" || eventType == "windows_dispatcher_MSG") {
            MSG* msg = static_cast<MSG*>(message);
            if (msg->message == WM_HOTKEY) {
                int id = msg->wParam;
                if (m_callbacks.contains(id)) {
                    m_callbacks[id]();
                    return true;
                }
            }
        }
        return false;
    }

private:
    WinGlobalShortcut() : m_nextId(1000) {
        if (qApp) {
            qApp->installNativeEventFilter(this);
        }
    }

    ~WinGlobalShortcut() {
        for (int id : m_callbacks.keys()) {
            UnregisterHotKey(NULL, id);
        }
    }

    int m_nextId;
    QMap<int, std::function<void()>> m_callbacks;
};

#endif // WINGLOBALSHORTCUT_H