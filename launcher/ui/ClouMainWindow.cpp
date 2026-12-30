#include "ClouMainWindow.h"

#include <QWebEnginePage>
#include <QHBoxLayout>
#include <QDebug>

ClouMainWindow::ClouMainWindow(QWidget *parent) : QMainWindow(parent)
{
        setWindowTitle("Clou Launcher");
    qDebug() << "ClouMainWindow constructor called";

    m_webView = new QWebEngineView(this);
    setCentralWidget(m_webView);

        m_webBridge = new WebBridge(this);
    m_webChannel = new QWebChannel(this);
    m_webChannel->registerObject(QStringLiteral("clouBridge"), m_webBridge);

    m_webView->page()->setWebChannel(m_webChannel);

    m_webView->load(QUrl("http://localhost:5201"));
}
