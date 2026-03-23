#ifndef WIDGET_H
#define WIDGET_H

#include <QDockWidget>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QSerialPort>
#include <QWidget>
#include <QPushButton>
#include <QNetworkInterface>
#include <QTcpServer>
#include <QTcpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_11_clicked();

    void on_checkBox_clicked(bool checked);

    void on_pushButton_8_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_7_clicked();

    void on_comboBox_9_currentTextChanged(const QString &arg1);

    void on_pushButton_5_clicked(bool checked);

    void on_comboBox_currentIndexChanged(int index);

private:
    Ui::Widget *ui;
    QSerialPort *serialport;
    QTcpServer *server;
    bool switchflag = false;
    bool timeflag = false;
    bool clearflag = false;
    int count = 0;
    void serialSend();
    QTimer *timer;
    QVector<QString> vector;
    QVector<QTcpSocket*> clients;
    QDockWidget *dock;
    QScrollArea *area;
};
#endif // WIDGET_H
