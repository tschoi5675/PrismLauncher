#pragma once

#include "ui/pages/BasePage.h"
#include <memory>
#include "QObjectPtr.h"
#include <QWidget>

class QVBoxLayout;
class InstanceList;
class AccountList;

class HomePage : public QWidget, public BasePage
{
    Q_OBJECT

public:
    explicit HomePage(std::shared_ptr<InstanceList> instances, shared_qobject_ptr<AccountList> accounts, QWidget *parent = nullptr);

    QString displayName() const override;
    QIcon icon() const override;
    QString id() const override;
    QString helpPage() const override;
    bool shouldDisplay() const override { return true; }
    void retranslate() override {}
    void openedImpl() override {}
    void closedImpl() override {};

private slots:
    void onPlayClicked();

private:
    void setupUi();
    std::shared_ptr<InstanceList> m_instances = nullptr;
    shared_qobject_ptr<AccountList> m_accounts = nullptr;
    QVBoxLayout *m_listLayout = nullptr;
};
