#include "piloageFourAmat.h"

piloageFourAmat::piloageFourAmat(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    card = Register_Card(PCI_9111DG, 0);

    qDebug() << "card : " << card;

    errRead = AI_VReadChannel(card, 0, AD_B_10_V, &voltage);
    qDebug() << "V : " << voltage;
    ui.lcd->display(voltage / 0.06666);

    ui.dial->setValue(0);

    //Timer
    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, QOverload<>::of(&piloageFourAmat::refreshTemp));
    timer->start(3000);
}

piloageFourAmat::~piloageFourAmat()
{
    fourOff();
    Release_Card(card);
}

void piloageFourAmat::refreshTemp() {
    errRead = AI_VReadChannel(card, 0, AD_B_10_V, &voltage);
    qDebug() << "V : " << voltage;
    //0 - 10 V      0 - 150 degres    =  0.0666666
    ui.lcd->display(voltage / 0.06666);

    //Protection
    if (voltage / 0.06666 > 60) {
        fourOff();
    }
}

void piloageFourAmat::fourOn(){
    const QString allume = "Allume";
    ui.labelOnOff->setText(allume);
    int dialValue = ui.dial->value();
    qDebug() << "DialValue : " << dialValue;
    if (dialValue <= 5) {
        errWrite = AO_VWriteChannel(card, 0, 10);
        ui.dial->setValue(99);
        ui.labelPuissance->setNum(100);
    }
    else {
        int valueFourDial = dialValue / 10;
        qDebug() << "Value Dial Four " << valueFourDial;
        errWrite = AO_VWriteChannel(card, 0, valueFourDial);
        ui.dial->setValue(dialValue);
        ui.labelPuissance->setNum(dialValue);
    }
}

void piloageFourAmat::fourOff() {
    const QString allume = "Eteint";
    ui.labelOnOff->setText(allume);
    errWrite = AO_VWriteChannel(card, 0, 0);
    ui.dial->setValue(0);
    ui.labelPuissance->setNum(0);
}


void piloageFourAmat::dialRelease() {
    int dialValue = ui.dial->value();
    if (dialValue >= 5) {
        fourOn();
    }else{
        fourOff();
    }
}
