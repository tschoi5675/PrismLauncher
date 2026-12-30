#include "HomePage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include "minecraft/auth/AccountList.h"
#include "Application.h"

#include "InstanceList.h"
#include "minecraft/MinecraftInstance.h"
#include "BaseInstance.h"
#include "ui/widgets/instance/InstanceItemWidget.h"

HomePage::HomePage(std::shared_ptr<InstanceList> instances, shared_qobject_ptr<AccountList> accounts, QWidget *parent)
    : QWidget(parent), BasePage(), m_instances(instances), m_accounts(accounts)
{
    setupUi();
}

QString HomePage::displayName() const
{
    return tr("Home");
}

QIcon HomePage::icon() const
{
    return QIcon::fromTheme("home");
}

QString HomePage::id() const
{
    return "home";
}

QString HomePage::helpPage() const
{
    return "Home";
}

void HomePage::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(25);
    mainLayout->setAlignment(Qt::AlignTop);

    // Header
    auto *headerLabel = new QLabel("Hi, PlayerName", this);
    auto defaultAccount = m_accounts->defaultAccount();
    if (defaultAccount) {
        headerLabel->setText(QString("Hi, %1").arg(defaultAccount->profileName()));
    }
    headerLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #007BFF;");
    headerLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(headerLabel);

    auto *avatarLabel = new QLabel(this);
    if (defaultAccount) {
        avatarLabel->setPixmap(defaultAccount->getFace().scaled(128, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    avatarLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(avatarLabel);

    // Play Buttons
    auto *playButtonsLayout = new QHBoxLayout();
    playButtonsLayout->setAlignment(Qt::AlignCenter);
    playButtonsLayout->setSpacing(15);

    auto *playButton = new QPushButton("Play", this);
    playButton->setFixedSize(100, 40);
    playButton->setStyleSheet("background-color: #007BFF; color: white; border-radius: 20px; font-weight: bold;");
    connect(playButton, &QPushButton::clicked, this, &HomePage::onPlayClicked);

    auto *askButton = new QPushButton("Ask Clou AI", this);
    askButton->setFixedSize(120, 40);
    askButton->setStyleSheet("background-color: #E9ECEF; color: #495057; border-radius: 20px; font-weight: bold;");

    playButtonsLayout->addWidget(playButton);
    playButtonsLayout->addWidget(askButton);
    mainLayout->addLayout(playButtonsLayout);

    // Mod Search
    auto *searchLayout = new QHBoxLayout();
    auto *searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Search mods, e.g. Sodium, Fabric, API...");
    searchBar->setFixedHeight(40);
    auto *searchButton = new QPushButton("Search", this);
    searchButton->setFixedSize(80, 40);
    searchLayout->addWidget(searchBar);
    searchLayout->addWidget(searchButton);
    mainLayout->addLayout(searchLayout);

    // Instances
    auto *instancesTitle = new QLabel("Instances", this);
    instancesTitle->setStyleSheet("font-size: 20px; font-weight: bold; color: #212529;");
    mainLayout->addWidget(instancesTitle);

    m_listLayout = new QVBoxLayout();
    m_listLayout->setSpacing(10);
    mainLayout->addLayout(m_listLayout);

    for (int i = 0; i < m_instances->count(); ++i)
    {
        auto instance = m_instances->at(i);
        m_listLayout->addWidget(new InstanceItemWidget(instance));
    }

    // Downloads
    auto *downloadsTitle = new QLabel("Downloads", this);
    downloadsTitle->setStyleSheet("font-size: 20px; font-weight: bold; color: #212529;");
    mainLayout->addWidget(downloadsTitle);
    mainLayout->addWidget(new QLabel("No active downloads.", this));

    mainLayout->addStretch();
}

void HomePage::onPlayClicked()
{
    if (m_instances->count() == 0) {
        return;
    }

    InstancePtr mostRecentInstance = m_instances->at(0);
    for (int i = 1; i < m_instances->count(); ++i)
    {
        auto instance = m_instances->at(i);
        if (instance->lastLaunch() > mostRecentInstance->lastLaunch()) {
            mostRecentInstance = instance;
        }
    }

    if (mostRecentInstance) {
        APPLICATION->launch(mostRecentInstance);
    }
}
