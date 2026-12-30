#include "InstanceItemWidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include "Application.h"
#include "minecraft/MinecraftInstance.h"
#include "DesktopServices.h"

InstanceItemWidget::InstanceItemWidget(InstancePtr instance, QWidget *parent)
    : QWidget(parent), m_instance(instance)
{
    setupUi();
}

void InstanceItemWidget::setupUi()
{
    setObjectName("InstanceItem");
    setStyleSheet(
        "#InstanceItem {"
        "    background-color: white;"
        "    border: 1px solid #DEE2E6;"
        "    border-radius: 8px;"
        "}"
    );
    setMinimumHeight(80);

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(15, 10, 15, 10);

    auto *infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(2);

    auto *nameLabel = new QLabel(m_instance->name(), this);
    nameLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #212529;");

    auto mcInstance = std::dynamic_pointer_cast<MinecraftInstance>(m_instance);
    QString versionString = mcInstance ? mcInstance->getStatusbarDescription() : "";
    auto *versionLabel = new QLabel(versionString, this);
    versionLabel->setStyleSheet("font-size: 12px; color: #6C757D;");

    infoLayout->addWidget(nameLabel);
    infoLayout->addWidget(versionLabel);
    infoLayout->addStretch();

    mainLayout->addLayout(infoLayout);
    mainLayout->addStretch();

    auto *launchButton = new QPushButton("Launch", this);
    connect(launchButton, &QPushButton::clicked, this, &InstanceItemWidget::onLaunchClicked);
    launchButton->setFixedSize(80, 35);
    launchButton->setStyleSheet("background-color: #212529; color: white; border-radius: 5px; font-weight: bold;");
    mainLayout->addWidget(launchButton);

    auto *folderButton = new QPushButton("Open Folder", this);
    connect(folderButton, &QPushButton::clicked, this, &InstanceItemWidget::onOpenFolderClicked);
    folderButton->setFixedSize(100, 35);
    folderButton->setStyleSheet("background-color: #F8F9FA; color: #212529; border: 1px solid #DEE2E6; border-radius: 5px;");
    mainLayout->addWidget(folderButton);

    auto *preparedLabel = new QPushButton("Prepared", this);
    preparedLabel->setFixedSize(80, 35);
    preparedLabel->setStyleSheet("background-color: #D4EDDA; color: #155724; border: 1px solid #C3E6CB; border-radius: 5px; font-weight: bold;");
    mainLayout->addWidget(preparedLabel);

    auto *manageButton = new QPushButton("Manage Mods", this);
    connect(manageButton, &QPushButton::clicked, this, &InstanceItemWidget::onManageModsClicked);
    manageButton->setFixedSize(120, 35);
    manageButton->setStyleSheet("background-color: #F8F9FA; color: #212529; border: 1px solid #DEE2E6; border-radius: 5px;");
    mainLayout->addWidget(manageButton);
}

void InstanceItemWidget::onLaunchClicked()
{
    APPLICATION->launch(m_instance);
}

void InstanceItemWidget::onOpenFolderClicked()
{
    DesktopServices::openPath(m_instance->instanceRoot());
}

void InstanceItemWidget::onManageModsClicked()
{
    APPLICATION->showInstanceWindow(m_instance, "mods");
}
