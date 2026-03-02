#include "mainwindow.h"

#include <QApplication>
#include "model.h"

int main(int argc, char *argv[])
{
    qDebug() << "chicken";
    QApplication a(argc, argv);
    model* m = new model();
    MainWindow w{m, nullptr};
    w.show();
    return a.exec();
}
