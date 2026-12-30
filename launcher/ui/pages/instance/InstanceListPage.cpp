#include "InstanceListPage.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QIcon>

#include "ui/widgets/instance/InstanceItemWidget.h"
#include "minecraft/MinecraftInstance.h"

InstanceListPage::InstanceListPage(std::shared_ptr<InstanceList> instances, QWidget *parent)
    : QWidget(parent), BasePage(), m_instances(instances)
{
    setupUi();
}

QString InstanceListPage::displayName() const
{
    return tr("Instances");
}

QIcon InstanceListPage::icon() const
{
    return QIcon::fromTheme("instances");
}

QString InstanceListPage::id() const
{
    return "instances";
}

QString InstanceListPage::helpPage() const
{
    return "Instances";
}

void InstanceListPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    mainLayout->setAlignment(Qt::AlignTop);

    auto *title = new QLabel("Instances", this);
    title->setStyleSheet("font-size: 24px; font-weight: bold; color: #212529;");
    mainLayout->addWidget(title);

    m_listLayout = new QVBoxLayout();
    m_listLayout->setSpacing(10);
    mainLayout->addLayout(m_listLayout);

    // Populate with real instance data
    for (int i = 0; i < m_instances->count(); ++i)
    {
        auto instance = m_instances->at(i);
        m_listLayout->addWidget(new InstanceItemWidget(instance));
    }

}
