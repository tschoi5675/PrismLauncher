#pragma once

#include <QWidget>

class QVBoxLayout;
class QPropertyAnimation;
class QButtonGroup;
class QPushButton;

class Sidebar : public QWidget
{
    Q_OBJECT

public:
    explicit Sidebar(QWidget *parent = nullptr);

signals:
    void pageChanged(int index);

protected:
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private slots:
    void onAnimationFinished();
    void onButtonClicked(int id);

private:
    void createButtons();

    bool m_isExpanded = false;
    QVBoxLayout *m_layout = nullptr;
    QPropertyAnimation *m_animation = nullptr;
    QButtonGroup *m_buttonGroup = nullptr;
    QList<QPushButton*> m_buttons;
};
