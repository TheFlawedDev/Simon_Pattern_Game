#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"
#include <QPushButton>
#include <QTimer>
#include <QPixmap>
#include <string>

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
    buttonPrefixes = std::map<QLabel*, QString>{};
    // 4. Update our frame dimensions to match the new scaled sheet
    frameWidth *= scaleFactor;   // Now it's 128
    frameHeight *= scaleFactor;  // Now it's 128

    buttonPNGPrefixes = {"Bl_Button", "Grn_Button"};

    initializeButtons();
    initializeSpriteSheets();
    initializeButtonLabels();

    // Scales Bomb Image
    // Place it on Bomblabel
    QPixmap scaled = getSpriteSheet("Bombbah");
    ui->Bomblabel->setPixmap(scaled);

    // Places Green Button Image on its ui label
    // ui->groupBox_btn_labels

    // scaled = getSpriteSheet("Grn_Button_FlatButton");
    //  ui->GreenBtnlabel->setPixmap(scaled);

    // scaled = getSpriteSheet("Bl_Button_FlatButton");
    // ui->BlueBtnlabel->setPixmap(scaled);

    scaled = getSpriteSheet("Count_Shell");
    ui->CounterLabel->setPixmap(scaled);

    // Connect button
    connect(ui->Grn_Button, &QPushButton::clicked, this, [=](){onPlayButtonClicked(reverseButtonIDs.at(ui->Grn_Button)); });

    connect(ui->Bl_Button,&QPushButton::clicked, this, [=](){onPlayButtonClicked(reverseButtonIDs.at(ui->Bl_Button)); });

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
        reverseButtonIDs[(QPushButton*) child] = index;
        connect((QPushButton*) child, &QPushButton::clicked, m, [=](bool _){m->update(index);}); // can capture button name
        connect(m, &model::disableButton, (QPushButton*) child, &QPushButton::setDisabled);
        index++;
    }
}

void MainWindow::initializeButtonLabels(){
    for (auto child : ui->groupBox_btn_labels->children()){
        QString prefix = QString::fromStdString(getPrefix(child));
        // QString prefix = buttonPrefixes.at((QLabel*) child);
        QPixmap flatButton = getSpriteSheet(prefix + "_FlatButton");
        ((QLabel*) child)->setPixmap(flatButton);
    }
}

void MainWindow::animate(int frames, int duration, QLabel *targetLabel, int currentFrame = 0){

    // 1. Calculate where on the sheet the current frame is located
    int xPosition = currentFrame * frameWidth;

    // 2. Define a rectangle to "crop" that specific frame
    QRect cropRect(xPosition, 0, frameWidth, frameHeight);

    QString sheetPrefix = QString::fromStdString(getPrefix(targetLabel));
    QPixmap spriteSheet = getSpriteSheet(sheetPrefix);


    // 3. Copy just that rectangle from the main sheet and apply it to the label
    targetLabel->setPixmap(spriteSheet.copy(cropRect));

    // 4. Advance to the next frame
    // 5. If we have shown all the frames, stop the timer and reset
    if (currentFrame < frames){
        QTimer::singleShot(duration, [=](){
            animate(frames, duration, targetLabel, currentFrame+1);
        });
    }
    else {
        resetButtonLabel(targetLabel);
    }
}

void MainWindow::resetButtonLabel(QLabel *targetLabel){
    targetLabel->clear();
    QString imagePrefix = QString::fromStdString(getPrefix(targetLabel));

    QPixmap image = getSpriteSheet(imagePrefix + "_FlatButton");
    targetLabel->setPixmap(image);
}

std::string MainWindow::getPrefix(QObject* obj){
    std::string name = obj->objectName().toStdString();
    int prefixIdentifierIndex = name.find("_Button");
    return name.substr(0, prefixIdentifierIndex + 7);
}

void MainWindow::onPlayButtonClicked(int buttonID)
{
    for (auto child : ui->groupBox_btn_labels->children()){
        if (getPrefix(child) == getPrefix(buttonIDs[buttonID])){
            animate(4, 80, (QLabel*) child);
            break;
        }
    }

    // // Setup the Timer
    // animationTimer = new QTimer(this);

    //  // Timer triggers updateSpriteFrame which takes in unique button id.
    // connect(animationTimer, &QTimer::timeout, this, [this, buttonID](){
    //     updateSpriteFrame(buttonID);
    // });

    // currentFrame = 0; // Reset to the beginning

    // // Start the timer.
    // // The number is milliseconds between frames. (100ms = 10 FPS)
    // animationTimer->start(20);
}

// void MainWindow::updateSpriteFrame(int buttonID)
// {
//     QPixmap spriteSheet;
//     QLabel *targetLabel = nullptr;

//     // 1. Calculate where on the sheet the current frame is located
//     int xPosition = currentFrame * frameWidth;

//     // 2. Define a rectangle to "crop" that specific frame
//     QRect cropRect(xPosition, 0, frameWidth, frameHeight);

//     switch (buttonID) {
//     case 1:
//         spriteSheet = getSpriteSheet("Bl_Button");
//         targetLabel = ui->Bl_Button_Label;
//         break;
//     case 2:
//         spriteSheet = getSpriteSheet("Grn_Button");
//         targetLabel = ui->Bl_Button_Label;
//         break;
//     default:
//         return;
//     }


//     // 3. Copy just that rectangle from the main sheet and apply it to the label
//     targetLabel->setPixmap(spriteSheet.copy(cropRect));

//     // 4. Advance to the next frame
//     currentFrame++;

//     // 5. If we have shown all the frames, stop the timer and reset
//     if (currentFrame >= totalFrames) {
//         targetLabel->clear();
//         animationTimer->stop();

//         switch (buttonID) {
//         case 1:
//             scaled = getSpriteSheet("Bl_FlatButton");
//             targetLabel->setPixmap(scaled);
//             break;
//         case 2:
//             scaled = getSpriteSheet("Grn_FlatButton");
//             targetLabel->setPixmap(scaled);
//             break;
//         default:
//             return;
//         }
//     }
// }

void MainWindow::initializeSpriteSheets(){
    int index = 0;
    for (auto btnLabel : ui->groupBox_btn_labels->children()){
        buttonPrefixes[(QLabel*) btnLabel] = buttonPNGPrefixes[index];
        index++;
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
