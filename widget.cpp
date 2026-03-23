#include "widget.h"
#include "ui_widget.h"
#include "mybutton.h"

#include <QGraphicsDropShadowEffect>
#include <QSerialPortInfo>
#include <QDebug>
#include <QMessageBox>
#include <QTimer>
#include <QThread>
#include <QTime>
#include <QScrollArea>
#include <QScrollBar>
#include <QPainter>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    QList<QSerialPortInfo> spi = QSerialPortInfo::availablePorts();
    serialport = new QSerialPort(this);
    for(const QSerialPortInfo &i:spi){ui->comboBox_9->addItem(i.portName());}

    ui->comboBox_17->setCurrentIndex(4);
    ui->checkBox->setEnabled(false);
    ui->textEdit->setFont(QFont(QString::fromLocal8Bit("楷体"),12));
    ui->tabWidget->tabBar()->hide();
    ui->tabWidget->setStyleSheet("QTabWidget{border:0px solid #55dbff;}");
    ui->tabWidget->setCurrentIndex(0);

    dock = new QDockWidget(this);
    area = new QScrollArea(this);
    dock->setFloating(true);
    QWidget *titleWidget = dock->titleBarWidget();
    QWidget *lEmptyWidget = new QWidget(this);
    dock->setTitleBarWidget(lEmptyWidget);
    dock->setStyleSheet("QDockWidget{background-color: rgb(255, 255, 255);padding:5px;}");
    area->setStyleSheet("QScrollArea{border-radius:15px;background-color:rgb(250, 250, 250);}");
    area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    delete titleWidget;
    dock->setWidget(area);
    dock->hide();

    connect(ui->comboBox_9,&MyComboBox::refresh,this,[=](){
        QList<QSerialPortInfo> spi = QSerialPortInfo::availablePorts();
        ui->comboBox_9->clear();
        serialport = new QSerialPort(this);
        for(const QSerialPortInfo &i:spi){ui->comboBox_9->addItem(i.portName());}
    });

    for(int i=10;i<18;i++){
        QString leName = QString("lineEdit_%1").arg(i);
        QString btnName = QString("pushButton_%1").arg(i+9);
        QLineEdit *lineedit = findChild<QLineEdit *>(leName);
        MyButton *btn = findChild<MyButton *>(btnName);
        connect(btn,&QPushButton::clicked,this,[=](){
            ui->lineEdit->setText(lineedit->text());
        });
    }

    timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
        serialSend();
        count++;
        if(count == ui->spinBox_2->value()){
            timer->stop();
            count = 0;
            ui->checkBox->setChecked(false);
            ui->spinBox->setEnabled(true);
            ui->spinBox_2->setEnabled(true);
            ui->lineEdit->setEnabled(true);
            ui->pushButton_4->setEnabled(true);
        }
    });
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_pushButton_clicked()
{
    if(!switchflag){
        if(ui->comboBox->currentIndex()==0){
            serialport->setPortName(ui->comboBox_9->currentText());
            serialport->setBaudRate(ui->comboBox_10->currentText().toInt());
            serialport->setFlowControl(QSerialPort::FlowControl(ui->comboBox_11->currentIndex()));
            switch (ui->comboBox_12->currentIndex()) {
            case 0:serialport->setParity(QSerialPort::Parity(0));
                break;
            case 1:serialport->setParity(QSerialPort::Parity(2));
                break;
            case 2:serialport->setParity(QSerialPort::Parity(3));
                break;
            }
            serialport->setDataBits(QSerialPort::DataBits(ui->comboBox_15->currentText().toUInt()));
            switch (ui->comboBox_16->currentIndex()) {
            case 0:serialport->setStopBits(QSerialPort::StopBits(1));
                break;
            case 1:serialport->setStopBits(QSerialPort::StopBits(3));
                break;
            case 2:serialport->setStopBits(QSerialPort::StopBits(2));
                break;
            }
            if(serialport->open(QIODevice::ReadWrite)){
                ui->pushButton->setStyleSheet("QPushButton{border-image: url(:/icon/open.png); }");
                switchflag = true;
                connect(serialport,&QSerialPort::readyRead,this,[=](){
                    // QTextCursor cursor = ui->textEdit->textCursor();
                    // cursor.movePosition(QTextCursor::End);
                    // ui->textEdit->setTextCursor(cursor);
                    if(timeflag){
                        ui->textEdit->insertPlainText(QTime::currentTime().toString("\n[hh:mm:ss]:"));
                    }
                    if(ui->pushButton_7->text() == "Abc")ui->textEdit->insertPlainText(serialport->readAll());
                    else {
                        QString lastShow;
                        QString tmp = serialport->readAll().toHex().toUpper();
                        for(int i = 0;i < tmp.size();i += 2){
                            lastShow += tmp.mid(i, 2) + " ";
                        }
                        ui->textEdit->insertPlainText(lastShow);
                    }
                    ui->label_4->setText(QString::number(ui->textEdit->toPlainText().length()));

                    ui->pushButton->setStyleSheet("QPushButton{border-image: url(:/icon/close.png); }");
                    QTime dieTime = QTime::currentTime().addMSecs(50);
                    while (QTime::currentTime() < dieTime) {
                        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
                    }
                    ui->pushButton->setStyleSheet("QPushButton{border-image: url(:/icon/open.png); }");
                    // QTextCursor cursor1 = ui->textEdit->textCursor();
                    // cursor1.movePosition(QTextCursor::End);
                    // ui->textEdit->setTextCursor(cursor1);
                });
                ui->label_24->setText("打开成功！");
                ui->label_24->setStyleSheet("QLabel{color: rgb(26, 188, 156);font: 75 11pt \"微软雅黑\";  }");
                ui->comboBox->setEnabled(false);
                ui->comboBox_9->setEnabled(false);
                ui->comboBox_10->setEnabled(false);
                ui->comboBox_11->setEnabled(false);
                ui->comboBox_12->setEnabled(false);
                ui->comboBox_15->setEnabled(false);
                ui->comboBox_16->setEnabled(false);
                ui->checkBox->setEnabled(true);
            }
            else{
                ui->label_24->setText("打开失败！");
                ui->label_24->setStyleSheet("QLabel{color: rgb(255, 0, 0);font: 75 11pt \"微软雅黑\";  }");
                QMessageBox mb;
                mb.setWindowTitle("串口打开失败!");
                mb.setText("串口可能被占用");
                mb.exec();
            }
        }
        else if(ui->comboBox->currentIndex()==1){

        }
        else if(ui->comboBox->currentIndex()==2){
            server = new QTcpServer(this);
            if(server->listen(QHostAddress(ui->comboBox_3->currentText()),ui->lineEdit_5->text().toInt())){
                connect(server,&QTcpServer::newConnection,this,[=](){
                    if(server->hasPendingConnections()){
                        QTcpSocket *client = server->nextPendingConnection();
                        connect(client,&QTcpSocket::readyRead,this,[=](){
                            ui->textEdit->insertPlainText(client->peerAddress().toString()+":->"+client->readAll()+"\n");
                        });
                        connect(client,&QTcpSocket::disconnected,this,[=](){
                            ui->textEdit->insertPlainText("客户退出: "+client->peerAddress().toString()+"\n");
                            for(auto i:clients){
                                if(i == client){
                                    clients.removeOne(i);
                                    break;
                                }
                            }
                            for(int i=0;i<ui->comboBox_2->count();i++){
                                if(ui->comboBox_2->itemText(i) == client->peerAddress().toString()){
                                    ui->comboBox_2->removeItem(i);
                                    break;
                                }
                            }
                            if(ui->comboBox_2->count() == 0)ui->comboBox_2->addItem("None");
                            client->deleteLater();
                        });
                        if(clients.size()==0)ui->comboBox_2->removeItem(0);
                        clients.append(client);
                        ui->lineEdit_6->setText(QString::number(ui->lineEdit_6->text().toInt()+1));
                        ui->comboBox_2->addItem(client->peerAddress().toString());
                        ui->textEdit->insertPlainText("新客户接入: "+client->peerAddress().toString()+"\n");
                    }
                });

                ui->pushButton->setStyleSheet("QPushButton{border-image: url(:/icon/open.png); }");
                switchflag = true;
                ui->label_24->setText("打开成功！");
                ui->label_24->setStyleSheet("QLabel{color: rgb(26, 188, 156);font: 75 11pt \"微软雅黑\";  }");
                ui->comboBox_3->setEnabled(false);
                ui->lineEdit_5->setEnabled(false);
                ui->checkBox->setEnabled(true);

            }
            else{
                ui->label_24->setText("打开失败！");
                ui->label_24->setStyleSheet("QLabel{color: rgb(255, 0, 0);font: 75 11pt \"微软雅黑\";  }");
                QMessageBox mb;
                mb.setWindowTitle("服务启动失败!");
                mb.setText("端口可能被占用");
                mb.exec();
            }

        }
    }
    else{
        if(ui->comboBox->currentIndex()==0){
            serialport->close();
            ui->pushButton->setStyleSheet("QPushButton{border-image: url(:/icon/close.png); }");
            switchflag = false;
            ui->label_24->setText("关闭成功！");
            if(ui->checkBox->checkState()){
                on_checkBox_clicked(false);
                ui->checkBox->setChecked(false);
            }
            ui->label_24->setStyleSheet("QLabel{color: rgb(26, 188, 156);font: 75 11pt \"微软雅黑\";  }");
            ui->comboBox->setEnabled(true);
            ui->comboBox_9->setEnabled(true);
            ui->comboBox_10->setEnabled(true);
            ui->comboBox_11->setEnabled(true);
            ui->comboBox_12->setEnabled(true);
            ui->comboBox_15->setEnabled(true);
            ui->comboBox_16->setEnabled(true);
            ui->checkBox->setEnabled(false);
        }
        else if(ui->comboBox->currentIndex()==1){

        }
        else if(ui->comboBox->currentIndex()==2){
            server->close();
            ui->pushButton->setStyleSheet("QPushButton{border-image: url(:/icon/close.png); }");
            switchflag = false;
            ui->label_24->setText("关闭成功！");
            ui->label_24->setStyleSheet("QLabel{color: rgb(26, 188, 156);font: 75 11pt \"微软雅黑\";  }");
            if(ui->checkBox->checkState()){
                on_checkBox_clicked(false);
                ui->checkBox->setChecked(false);
            }
            ui->comboBox_3->setEnabled(true);
            ui->lineEdit_5->setEnabled(true);
            ui->checkBox->setEnabled(false);
        }
    }
}

void Widget::on_pushButton_6_clicked()
{
    serialSend();
    if(ui->label_24->text()!="发送成功!")return ;
    for(auto i:vector){
        if(i == ui->lineEdit->text())return;
    }
    if(!clearflag&&ui->lineEdit->text().size()>0)vector.append(ui->lineEdit->text());
    QVBoxLayout *vlayout = new QVBoxLayout;
    QWidget *pWgt = new QWidget;
    QPushButton *btn1 = new QPushButton;
    btn1->setFixedSize(150,3);
    btn1->setStyleSheet("background-color:rgb(255, 0, 0);margin-left:20px;border:0px solid #55dbff;");
    vlayout->addWidget(btn1);
    for(auto i:vector){
        MyButton *btn = new MyButton(area);
        btn->setText(i);
        btn->setFixedSize(160,50);
        btn->setStyleSheet("QPushButton{border:2px solid #55dbff;border-radius:5px;font: 75 11pt \"楷体\";}");
        vlayout->addWidget(btn);
        connect(btn,&QPushButton::clicked,this,[=](){
            ui->lineEdit->setText(btn->text());
        });
    }

    QHBoxLayout *hlayout = new QHBoxLayout;
    QSpacerItem *spacerl = new QSpacerItem(55,0, QSizePolicy::Minimum, QSizePolicy::Minimum);
    QSpacerItem *spacerr = new QSpacerItem(55,0,QSizePolicy::Expanding,QSizePolicy::Fixed);
    QGraphicsDropShadowEffect *shadow_effect = new QGraphicsDropShadowEffect(this);
    shadow_effect->setOffset(0, 0);
    //阴影颜色
    shadow_effect->setColor(QColor(0xff, 0x00, 0x00, 255));
    //阴影半径
    shadow_effect->setBlurRadius(22);
    hlayout->addSpacerItem(spacerl);
    QPushButton *btn = new QPushButton("清空");
    btn->setGraphicsEffect(shadow_effect);
    btn->setFixedSize(50,50);
    btn->setStyleSheet("QPushButton{border:2px solid #ff0000;border-radius:20px;font: 75 12pt \"楷体\";}");
    hlayout->addWidget(btn);
    hlayout->addSpacerItem(spacerr);

    vlayout->addLayout(hlayout);
    connect(btn,&QPushButton::clicked,this,[=](){
        vector.clear();
        clearflag = true;
        on_pushButton_6_clicked();
        clearflag = false;
    });
    pWgt->setLayout(vlayout);
    area->setWidget(pWgt);
    area-> verticalScrollBar()->setValue(area->verticalScrollBar()->maximum());
}
void Widget::on_pushButton_4_clicked()
{
    ui->lineEdit->clear();
    ui->label_3->setText("0");
}

void Widget::on_pushButton_11_clicked()
{
    ui->textEdit->clear();
    ui->label_4->setText("0");
}

void Widget::on_checkBox_clicked(bool checked)
{
    if(checked){
        timer->start(ui->spinBox->value());
        ui->spinBox->setEnabled(false);
        ui->spinBox_2->setEnabled(false);
        ui->lineEdit->setEnabled(false);
        ui->pushButton_4->setEnabled(false);
    }
    else{
        timer->stop();
        count = 0;
        ui->spinBox->setEnabled(true);
        ui->spinBox_2->setEnabled(true);
        ui->lineEdit->setEnabled(true);
        ui->pushButton_4->setEnabled(true);
    }
}

void Widget::serialSend()
{
    if(switchflag){
        uint8_t n = 0;
        if(ui->pushButton_3->text() == "Abc"){
            if(ui->comboBox_17->currentText() == "无追加")n = serialport->write(ui->lineEdit->text().toStdString().c_str());
            else if(ui->comboBox_17->currentText() == "\\n")n = serialport->write(((ui->lineEdit->text().toStdString())+'\n').c_str());
            else if(ui->comboBox_17->currentText() == "\\r")n = serialport->write(((ui->lineEdit->text().toStdString())+'\r').c_str());
            else if(ui->comboBox_17->currentText() == "\\n\\r")n = serialport->write(((ui->lineEdit->text().toStdString())+'\n'+'\r').c_str());
            else if(ui->comboBox_17->currentText() == "\\r\\n")n = serialport->write(((ui->lineEdit->text().toStdString())+'\r'+'\n').c_str());
        }
        else{
            ui->comboBox_17->setCurrentIndex(0);
            QByteArray sendData = ui->lineEdit->text().toLocal8Bit();
            if(sendData.size() % 2 != 0){
                    ui->label_24->setText("Error Input!");
                    ui->label_24->setStyleSheet("QLabel{color: rgb(255, 0, 0);font: 75 11pt \"微软雅黑\";  }");
                    return;
            }
            for(char c : sendData){
                if(!std::isxdigit(c)){
                    ui->label_24->setText("Error Input!");
                    ui->label_24->setStyleSheet("QLabel{color: rgb(255, 0, 0);font: 75 11pt \"微软雅黑\";  }");
                    return;
                }
            }
            if(ui->comboBox_17->currentText() == "无追加")n = serialport->write(QByteArray::fromHex(sendData));
            else if(ui->comboBox_17->currentText() == "\\n")n = serialport->write(QByteArray::fromHex(sendData.append("0A")));
            else if(ui->comboBox_17->currentText() == "\\r")n = serialport->write(QByteArray::fromHex(sendData.append("0D")));
            else if(ui->comboBox_17->currentText() == "\\n\\r")n = serialport->write(QByteArray::fromHex(sendData.append("0A0D")));
            else if(ui->comboBox_17->currentText() == "\\r\\n")n = serialport->write(QByteArray::fromHex(sendData.append("0D0A")));
        }
        ui->label_24->setText("发送成功!");
        ui->label_24->setStyleSheet("QLabel{color: rgb(26, 188, 156);font: 75 11pt \"微软雅黑\";  }");
        ui->label_3->setText(QString::number(n));
    }
    else{
        ui->label_24->setText("串口未打开!");
        ui->label_24->setStyleSheet("QLabel{color: rgb(255, 0, 0);font: 75 11pt \"微软雅黑\";  }");
    }
}

void Widget::on_pushButton_8_clicked()
{
    if(timeflag){
        timeflag = false;
        ui->pushButton_8->setStyleSheet("QPushButton{border-radius:6px;border-image: url(:/icon/time.png);}");
    }else{
        timeflag = true;
        ui->pushButton_8->setStyleSheet("QPushButton{border-radius:6px;border-image: url(:/icon/time1.png);}");
    }
}

void Widget::on_pushButton_3_clicked()
{
    if(ui->pushButton_3->text() == "Abc"){
        ui->comboBox_17->setCurrentIndex(0);
        ui->pushButton_3->setText("Hex");
        ui->lineEdit->setText(QString::fromUtf8(ui->lineEdit->text().toUtf8().toHex()));
    }
    else{
        ui->comboBox_17->setCurrentIndex(4);
        ui->pushButton_3->setText("Abc");
        ui->lineEdit->setText(QString::fromUtf8(QByteArray::fromHex(ui->lineEdit->text().toUtf8())));
    }
}

void Widget::on_pushButton_7_clicked()
{
    if(ui->pushButton_7->text() == "Abc"){
        ui->pushButton_7->setText("Hex");
        QString lastShow;
        QString tmp = ui->textEdit->toPlainText().toUtf8().toHex().toUpper();
        for(int i = 0;i < tmp.size();i += 2){
            lastShow += tmp.mid(i, 2) + " ";
        }
        ui->textEdit->setText(lastShow);
    }
    else{
        ui->pushButton_7->setText("Abc");
        ui->textEdit->setText(QString::fromUtf8(QByteArray::fromHex(ui->textEdit->toPlainText().toUtf8())));
    }
}
void Widget::on_comboBox_9_currentTextChanged(const QString &arg1)
{
    QSerialPortInfo x(arg1);
    ui->label_19->setText(x.description());
}

void Widget::on_pushButton_5_clicked(bool checked)
{
    if(checked){
        dock->show();
        dock->setGeometry(ui->pushButton_5->mapToGlobal(QPoint(0, 0)).x(),ui->pushButton_5->mapToGlobal(QPoint(0, 0)).y()-250,200,240);
    }
    else{
        dock->hide();
    }
}


void Widget::on_comboBox_currentIndexChanged(int index)
{
    ui->tabWidget->setCurrentIndex(index);
    switch(ui->tabWidget->currentIndex()){
    case 0:{
        ui->label_2->setText("串口参数配置");
    }
        break;
    case 1:{
        ui->label_2->setText("TCP客户端参数配置");
    }
        break;
    case 2:{
        ui->label_2->setText("TCP服务端参数配置");
        auto allIP = QNetworkInterface::allAddresses();
        for (uint8_t index = 1; index < allIP.size();index+=2)ui->comboBox_3->addItem(allIP.at(index).toString());
    }
        break;
    }
}

