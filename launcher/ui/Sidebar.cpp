#include "Sidebar.h"

#include <QVBoxLayout>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QScrollArea>
#include <QIcon>
#include <QButtonGroup>

Sidebar::Sidebar(QWidget *parent) : QWidget(parent)
{
    setFixedWidth(56);
    setObjectName("Sidebar");
    setStyleSheet("#Sidebar { background-color: rgba(255, 255, 255, 0.8); border-right: 1px solid #E5E7EB; }");

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(5, 10, 5, 10);
    m_layout->setSpacing(10);
    m_layout->setAlignment(Qt::AlignTop);

    m_buttonGroup = new QButtonGroup(this);
    connect(m_buttonGroup, &QButtonGroup::idClicked, this, &Sidebar::onButtonClicked);

    createButtons();

    m_animation = new QPropertyAnimation(this, "minimumWidth");
    m_animation->setDuration(200);
    m_animation->setEasingCurve(QEasingCurve::InOutQuad);
    connect(m_animation, &QPropertyAnimation::finished, this, &Sidebar::onAnimationFinished);
}

void Sidebar::createButtons()
{
    const char* button_names[] = {"Home", "Mods", "Worlds", "Servers", "Instances", "Settings"};
    const char* icon_paths[] = {":/clou_ui/home.svg", ":/clou_ui/mods.svg", ":/clou_ui/worlds.svg", ":/clou_ui/servers.svg", ":/clou_ui/instances.svg", ":/clou_ui/settings.svg"};
    int id = 0;
    for (const char* text : button_names) {
        QPushButton *button = new QPushButton(this);
        button->setCheckable(true);
        button->setAutoExclusive(true);
        button->setIcon(QIcon(icon_paths[id]));
        button->setText(text);
        button->setMinimumHeight(40);
        button->setStyleSheet(
            "QPushButton {"
            "    background-color: transparent;"
            "    border: none;"
            "    color: #374151;"
            "    text-align: left;"
            "    padding-left: 15px;"
            "}"
            "QPushButton:checked {"
            "    background-color: #EFF6FF;"
            "    color: #0284C7;"
            "    border: 1px solid #DBEAFE;"
            "    border-radius: 5px;"
            "}"
            "QPushButton:hover {"
            "    background-color: #F9FAFB;"
            "}"
        );
        m_layout->addWidget(button);
        m_buttonGroup->addButton(button, id++);
        m_buttons.append(button);
    }
}

void Sidebar::enterEvent(QEnterEvent *event)
{
    m_animation->setStartValue(width());
    m_isExpanded = true;
    m_animation->setDirection(QAbstractAnimation::Forward);
    m_animation->setStartValue(width());
    m_animation->setEndValue(200);
    m_animation->start();
    QWidget::enterEvent(event);
}

void Sidebar::leaveEvent(QEvent *event)
{
    m_animation->setStartValue(width());
    m_isExpanded = false;
    for (auto *button : m_buttons) {
        button->setText("");
    }
    m_animation->setDirection(QAbstractAnimation::Backward);
    m_animation->setStartValue(width());
    m_animation->setEndValue(56);
    m_animation->start();
    QWidget::leaveEvent(event);
}

void Sidebar::onAnimationFinished()
{
    if (m_isExpanded) {
        const char* button_names[] = {"Home", "Mods", "Worlds", "Servers", "Instances", "Settings"};
        for (int i = 0; i < m_buttons.size(); ++i) {
            m_buttons[i]->setText(button_names[i]);
        }
    }
}

void Sidebar::onButtonClicked(int id)
{
    emit pageChanged(id);
}
