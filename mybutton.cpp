#include "mybutton.h"
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include<QtDebug>
MyButton::MyButton(QWidget* parent):QPushButton(parent)
{

}

void MyButton::enterEvent(QEnterEvent *event)
{
    setFixedSize(width()+5,height()+5);
    //设置具体阴影
    QGraphicsDropShadowEffect *shadow_effect = new QGraphicsDropShadowEffect(this);
    shadow_effect->setOffset(0, 0);
    //阴影颜色
    shadow_effect->setColor(QColor(0x55, 0xdb, 0xff, 255));
    //阴影半径
    shadow_effect->setBlurRadius(22);

    setGraphicsEffect(shadow_effect);
    QPushButton::enterEvent(event);
}

void MyButton::leaveEvent(QEvent *event)
{
    setFixedSize(width()-5,height()-5);
    setGraphicsEffect(nullptr);
    QPushButton::leaveEvent(event);
}
