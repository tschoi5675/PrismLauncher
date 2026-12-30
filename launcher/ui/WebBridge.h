#pragma once

#include <QObject>

class ClouMainWindow;

class WebBridge : public QObject
{
    Q_OBJECT
public:
    explicit WebBridge(ClouMainWindow *parent);

private:
    ClouMainWindow *m_mainWindow = nullptr;

public slots:
    Q_INVOKABLE QString getInstances();
    Q_INVOKABLE void launchInstance(const QString &instanceId);
};
