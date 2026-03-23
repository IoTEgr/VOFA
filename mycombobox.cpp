#include "mycombobox.h"

#include <QWheelEvent>

#include<QAbstractItemView>

MyComboBox::MyComboBox(QWidget *parent):QComboBox(parent)
{

}

void MyComboBox::mousePressEvent(QMouseEvent *e)
{
    if(e->button() == Qt::LeftButton){
        emit refresh();
        adjustFixedSize();
    }
    QComboBox::mousePressEvent(e);
}

void MyComboBox::adjustFixedSize()
{
    QFontMetrics fm(this->font());
    QRect rect;
    int max_len = 0;
    for (int i = 0; i < this->count(); i++)
    {
        rect = fm.boundingRect(this->itemText(i)); //获得字符串所占的像素大小
        if (max_len < rect.width())
        {
            max_len = rect.width();
        }
    }
    max_len *= 1.3;
    int w = qMax(max_len, this->width());
    this->view()->setFixedWidth(w);
    this->setMinimumWidth(w);
}
