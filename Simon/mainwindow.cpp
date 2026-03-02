#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"
#include <QPushButton>

MainWindow::MainWindow(model* m, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // QPalette pal = ui->pushButton->palette();
    // pal.setColor(QPalette::Button, QColor(Qt::red));
    // ui->pushButton->setAutoFillBackground(true);
    // ui->pushButton->setPalette(pal);
    // ui->pushButton->update();
    for (auto child : ui->groupBox->children()){
        connect((QPushButton*) child, &QPushButton::clicked, m, &model::update); // can capture button name
    }

    QPixmap pix(":/new/prefix2/Bombbah.png");

    int scaleFactor = 4;
    QPixmap scaled = pix.scaled(128 * scaleFactor, 128* scaleFactor,
                                Qt::KeepAspectRatio,
                                Qt::FastTransformation);

    ui->label->setPixmap(scaled);




}

// void MainWindow::buttonFlashes(int ID, float seconds){

// }

// void MainWindow::selectDifficultyOption(QString option){

// }


// void Run(){
//     while (true){

//     }
// }

MainWindow::~MainWindow()
{
    delete ui;
}
