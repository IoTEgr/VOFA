#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <QPushButton>



class MyButton : public QPushButton
{
public:
    MyButton(QWidget* parent);
protected:
    void enterEvent(QEnterEvent *event)override;
    void leaveEvent(QEvent *event)override;
};

#endif // MYBUTTON_H
