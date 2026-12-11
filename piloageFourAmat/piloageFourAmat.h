
#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_piloageFourAmat.h"


#include <windows.h>
#include "Dask64.h"
#include "qdebug.h"

#include <qtimer.h>

#include <qabstractslider.h>
#include <QDial>
#include <qlabel.h>

class piloageFourAmat : public QMainWindow
{
    Q_OBJECT

public:
    piloageFourAmat(QWidget* parent = nullptr);
    ~piloageFourAmat();
    void refreshTemp();

public slots : 
    void fourOn();
    void fourOff();
    void dialRelease();

private:
    Ui::piloageFourAmatClass ui;
    I16 card = -1;
    I16 errRead;
    I16 errWrite;
    F64 voltage = 0;
};
