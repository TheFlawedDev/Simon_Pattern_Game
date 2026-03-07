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
    ui->toastyLabel->setVisible(false);

    this->m = m;
    totalFrames = 14;       // Example: animation has 4 frames
    frameWidth = 32;       // The width of ONE frame (before scaling)
    frameHeight = 32;      // The height of ONE frame (before scaling)
    scaleFactor = 4;
    // 4. Update our frame dimensions to match the new scaled sheet
    frameWidth *= scaleFactor;   // Now it's 128
    frameHeight *= scaleFactor;  // Now it's 128

    initializeButtons();

    // Scales Bomb Image
    // Place it on Bomblabel
    QPixmap scaled = getSpriteSheet("Bombbah");
    ui->Bomblabel->setPixmap(scaled);

    // Places Green Button Image on its ui label
    scaled = getSpriteSheet("Grn_FlatButton");
     ui->GreenBtnlabel->setPixmap(scaled);

    scaled = getSpriteSheet("Bl_FlatButton");
    ui->BlueBtnlabel->setPixmap(scaled);

    scaled = getSpriteSheet("Count_Shell");
    ui->CounterLabel->setPixmap(scaled);

    // Connect button
    connect(ui->pushButton_2, &QPushButton::clicked, this, [=](){onPlayButtonClicked(2); });

    connect(ui->pushButton,&QPushButton::clicked, this, [=](){onPlayButtonClicked(1); });

    //view to model
    connect(ui->comboBox, &QComboBox::textActivated, m, &model::updateDifficulty);

    connect(ui->pushButton_start, &QPushButton::clicked, m, &model::startGame);


    // model to view
    connect(m, &model::updateCount, ui->CounterLabel, &QLabel::setText);

    connect(m, &model::buttonHighlights, this, &MainWindow::buttonFlashes);

    connect(m, &model::setToastText, ui->toastyLabel, &QLabel::setText);

    connect(m, &model::setToastVisibility, ui->toastyLabel, &QLabel::setVisible);

    connect(m, &model::disableStart, ui->pushButton_start, &QLabel::setDisabled);

    // set box options
    connect(m, &model::setDifficultyOptions, ui->comboBox, [=](QStringList options){updateGameDifficulty(options);});
    // sets progress bar

    connect(m, &model::setStartingDifficulty, ui->comboBox, &QComboBox::setCurrentIndex);

}

void MainWindow::buttonFlashes(int ID){
    onPlayButtonClicked(ID);
}

void MainWindow::initializeButtons(){
    int index = 1;
    for (auto child : ui->groupBox->children()){
        buttonIDs[index] = (QPushButton*) child;
        connect((QPushButton*) child, &QPushButton::clicked, m, [=](bool _){m->update(index);}); // can capture button name
        connect(m, &model::disableButton, (QPushButton*) child, &QPushButton::setDisabled);
        index++;
    }
}

void MainWindow::onPlayButtonClicked(int buttonID)
{
    // Setup the Timer
    animationTimer = new QTimer(this);

     // Timer triggers updateSpriteFrame which takes in unique button id.
    connect(animationTimer, &QTimer::timeout, this, [this, buttonID](){
        updateSpriteFrame(buttonID);
    });

    currentFrame = 0; // Reset to the beginning

    // Start the timer.
    // The number is milliseconds between frames. (100ms = 10 FPS)
    animationTimer->start(20);
}

void MainWindow::updateSpriteFrame(int buttonID)
{
    QPixmap spriteSheet;
    QLabel *targetLabel = nullptr;

    // 1. Calculate where on the sheet the current frame is located    
    int xPosition = currentFrame * frameWidth;

    // 2. Define a rectangle to "crop" that specific frame
    QRect cropRect(xPosition, 0, frameWidth, frameHeight);

    switch (buttonID) {
    case 1:
        spriteSheet = getSpriteSheet("Bl_Button");
        targetLabel = ui->BlueBtnlabel;
        break;
    case 2:
        spriteSheet = getSpriteSheet("Grn_Button");
        targetLabel = ui->GreenBtnlabel;
        break;
    default:
        return;
    }


    // 3. Copy just that rectangle from the main sheet and apply it to the label
    targetLabel->setPixmap(spriteSheet.copy(cropRect));

    // 4. Advance to the next frame
    currentFrame++;

    // 5. If we have shown all the frames, stop the timer and reset
    if (currentFrame >= totalFrames) {
        targetLabel->clear();
        animationTimer->stop();

        switch (buttonID) {
        case 1:
            scaled = getSpriteSheet("Bl_FlatButton");
            targetLabel->setPixmap(scaled);
            break;
        case 2:
            scaled = getSpriteSheet("Grn_FlatButton");
            targetLabel->setPixmap(scaled);
            break;
        default:
            return;
        }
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

void MainWindow::updateGameDifficulty(QStringList difficulty){
    ui->comboBox->clear();
    ui->comboBox->insertItems(0, difficulty);
}



MainWindow::~MainWindow()
{
    delete ui;
}
