#include "ui/drawcontrolpanel.h"
#include <QApplication>
#include <QMainWindow>
#include <QObject>
#include "canvas/drawcanvas.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    DrawControlPanel w;  
    w.show();
    return a.exec();
}
