#include "server_window.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    qDebug() << "Qt Version:" << qVersion();
    QApplication a(argc, argv);
    ui::ServerWindow w;
    w.show();
    return a.exec();
}