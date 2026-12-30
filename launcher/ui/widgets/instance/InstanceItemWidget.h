#pragma once

#include <QWidget>
#include "BaseInstance.h"
#include <memory>

class QLabel;

class InstanceItemWidget : public QWidget
{
    Q_OBJECT

public:
    explicit InstanceItemWidget(InstancePtr instance, QWidget *parent = nullptr);

private slots:
    void onLaunchClicked();
    void onOpenFolderClicked();
    void onManageModsClicked();

private:
    void setupUi();
    InstancePtr m_instance = nullptr;
};
