#include "piloageFourAmat.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    piloageFourAmat w;
    w.show();
    return a.exec();
}
