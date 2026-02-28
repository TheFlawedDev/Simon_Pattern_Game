#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // QPalette pal = ui->pushButton->palette();
    // pal.setColor(QPalette::Button, QColor(Qt::red));
    // ui->pushButton->setAutoFillBackground(true);
    // ui->pushButton->setPalette(pal);
    // ui->pushButton->update();


}

MainWindow::~MainWindow()
{
    delete ui;
}
