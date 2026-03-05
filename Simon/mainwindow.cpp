#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"
#include <QPushButton>
#include <QTimer>
#include <QPixmap>

MainWindow::MainWindow(model* m, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // 2. Load the full spritesheet PNG
    QPixmap rawSheet(":/assets/Grn_Button.png");
    // 4.1 set default button static state
    QPixmap flatPix(":/assets/Grn_FlatButton.png");
    QPixmap pix(":/assets/Bombbah.png");
        // 1. Setup the math
    totalFrames = 4;       // Example: animation has 4 frames
    frameWidth = 32;       // The width of ONE frame (before scaling)
    frameHeight = 32;      // The height of ONE frame (before scaling)
    scaleFactor = 4;
    // 4. Update our frame dimensions to match the new scaled sheet
    frameWidth *= scaleFactor;   // Now it's 128
    frameHeight *= scaleFactor;  // Now it's 128


    for (auto child : ui->groupBox->children()){
        connect((QPushButton*) child, &QPushButton::clicked, m, &model::update); // can capture button name
    }

    QPixmap scaled = pix.scaled(128 * scaleFactor, 128* scaleFactor,
                                Qt::KeepAspectRatio,
                                Qt::FastTransformation);

    ui->label->setPixmap(scaled);

    // 3. Scale the ENTIRE sheet at once to keep it crisp
    spriteSheet = rawSheet.scaled(rawSheet.width() * scaleFactor,
                                  rawSheet.height() * scaleFactor,
                                  Qt::KeepAspectRatio,
                                  Qt::FastTransformation);


    QPixmap scaled2 = flatPix.scaled(frameWidth, frameHeight, Qt::KeepAspectRatio, Qt::FastTransformation);

     ui->GreenBtnlabel->setPixmap(scaled2);

    // 5. Setup the Timer
    animationTimer = new QTimer(this);
    connect(animationTimer, &QTimer::timeout, this, &MainWindow::updateSpriteFrame);

    // Connect your button
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onPlayButtonClicked);

    connect(ui->pushButton_2,&QPushButton::clicked, this, &MainWindow::onPlayButtonClicked);

    // Mode game update
    connect(ui->comboBox, &QComboBox::textActivated, m, &model::updateDifficulty);
}

// void MainWindow::initializeTimers(){

// }

// void MainWindow::initializeButtons(){
//     for (auto child : ui->groupBox->children()){
//         connect((QPushButton*) child, &QPushButton::clicked, m, &model::update); // can capture button name
//     }
// }

void MainWindow::onPlayButtonClicked()
{
    currentFrame = 0; // Reset to the beginning

    // Start the timer.
    // The number is milliseconds between frames. (100ms = 10 FPS)
    animationTimer->start(20);
}

void MainWindow::updateSpriteFrame()
{
    // Check what button was pushed by checking its id
    // auto buttonID = sender();
    // if(if){
    // }
    // 1. Calculate where on the sheet the current frame is located    
    int xPosition = currentFrame * frameWidth;

    // 2. Define a rectangle to "crop" that specific frame
    QRect cropRect(xPosition, 0, frameWidth, frameHeight);

    QPixmap spriteSheet = getSpriteSheet("Grn_Button");

    // 3. Copy just that rectangle from the main sheet and apply it to the label
    ui->GreenBtnlabel->setPixmap(spriteSheet.copy(cropRect));

    // 4. Advance to the next frame
    currentFrame++;

    // 5. If we have shown all the frames, stop the timer!
    if (currentFrame >= totalFrames) {
        animationTimer->stop();
    }
}

QPixmap MainWindow::getSpriteSheet(QString sheetName){
    QPixmap rawSheet(":/assets/"+sheetName+".png");
    QPixmap spriteSheet = rawSheet.scaled(rawSheet.width() * scaleFactor,
                                  rawSheet.height() * scaleFactor,
                                  Qt::KeepAspectRatio,
                                  Qt::FastTransformation);
    return spriteSheet;
}

// void MainWindow::buttonFlashes(int ID, float seconds){
//     auto button = *((QPushButton*) ID);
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
