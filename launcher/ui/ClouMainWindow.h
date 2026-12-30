#pragma once

#include <QMainWindow>

#include <QWebEngineView>
#include <QWebChannel>
#include "WebBridge.h"

class ClouMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ClouMainWindow(QWidget *parent = nullptr);

private:
        QWebEngineView *m_webView = nullptr;
    QWebChannel *m_webChannel = nullptr;
    WebBridge *m_webBridge = nullptr;
};
