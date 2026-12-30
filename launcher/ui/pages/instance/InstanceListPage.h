#pragma once

#include <QWidget>
#include "ui/pages/BasePage.h"
#include "InstanceList.h"
#include <memory>

class QVBoxLayout;

class InstanceListPage : public QWidget, public BasePage
{
    Q_OBJECT

public:
    explicit InstanceListPage(std::shared_ptr<InstanceList> instances, QWidget *parent = nullptr);

    QString displayName() const override;
    QIcon icon() const override;
    QString id() const override;
    QString helpPage() const override;
    bool shouldDisplay() const override { return true; }
    void retranslate() override {}
    void openedImpl() override {}
    void closedImpl() override {}

private:
    void setupUi();
    std::shared_ptr<InstanceList> m_instances = nullptr;
    QVBoxLayout *m_listLayout = nullptr;
};
