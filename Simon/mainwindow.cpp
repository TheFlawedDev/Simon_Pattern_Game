#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"
#include <QPushButton>
#include <QTimer>
#include <QPixmap>
#include <string>
#include <QFontDatabase>

MainWindow::MainWindow(model* m, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->toastyLabel->setVisible(false);

    // load the font from Resources
    int fontId = QFontDatabase::addApplicationFont(":/resources/Retro_Gaming.ttf");
    QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).first();
    QFont pixelFont(fontFamily,35);

    // apply font to game counter label
    ui->CounterLabel->setFont(pixelFont);
    ui->toastyLabel->setFont(pixelFont);

    this->m = m;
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
    QPixmap scaled = getSpriteSheet("Bombbah_Button");
    ui->Bomb_Button_label->setPixmap(scaled);

    // Places Green Button Image on its ui label
    // ui->groupBox_btn_labels

    // scaled = getSpriteSheet("Grn_Button_FlatButton");
    //  ui->GreenBtnlabel->setPixmap(scaled);

    // scaled = getSpriteSheet("Bl_Button_FlatButton");
    // ui->BlueBtnlabel->setPixmap(scaled);

    // scaled = getSpriteSheet("Count_Shell");
    // ui->CounterLabel->setPixmap(scaled);

    // Connect button
    connect(ui->Grn_Button, &QPushButton::clicked, this, [=](){onPlayButtonClicked(reverseButtonIDs.at(ui->Grn_Button), false); });

    connect(ui->Bl_Button,&QPushButton::clicked, this, [=](){onPlayButtonClicked(reverseButtonIDs.at(ui->Bl_Button), false); });

    //view to model
    connect(ui->comboBox, &QComboBox::textActivated, m, &model::updateDifficulty);

    connect(ui->pushButton_start, &QPushButton::clicked, m, &model::startGame);


    // model to view
    connect(m, &model::updateCount, ui->CounterLabel, &QLabel::setText);

    connect(m, &model::buttonHighlights, this, &MainWindow::buttonFlashes);

    connect(m, &model::setToastText, ui->toastyLabel, &QLabel::setText);

    connect(m, &model::setToastVisibility, ui->toastyLabel, &QLabel::setVisible);

    connect(m, &model::disableStart, ui->pushButton_start, &QLabel::setDisabled);

    connect(m, &model::updatePercent, ui->progressBar, &QProgressBar::setValue);

    // set box options
    connect(m, &model::setDifficultyOptions, ui->comboBox, [=](QStringList options){updateGameDifficulty(options);});
    // sets progress bar

    connect(m, &model::setStartingDifficulty, ui->comboBox, &QComboBox::setCurrentIndex);

    connect(m, &model::endGame, this, &MainWindow::gameEndingAnimation);

}

void MainWindow::gameEndingAnimation(){
    QPixmap ani = getSpriteSheet("Explosion_Bomb");
    animate(23,50,ui->Bomb_Button_label,false,true,0);
}

void MainWindow::buttonFlashes(int ID){
    onPlayButtonClicked(ID, true);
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



void MainWindow::animate(int frames, int duration, QLabel *targetLabel, bool isFlash, bool explosion = false, int currentFrame = 0){

    // 1. Calculate where on the sheet the current frame is located
    int xPosition = currentFrame * frameWidth;

    // 2. Define a rectangle to "crop" that specific frame
    QRect cropRect(xPosition, 0, frameWidth, frameHeight);

    QString sheetPrefix = QString::fromStdString(getPrefix(targetLabel));


    if(isFlash){
        sheetPrefix += "_Flash";
    }

     if(explosion){
        // 1. Calculate where on the sheet the current frame is located
        xPosition = currentFrame * 128*4;

        // 2. Define a rectangle to "crop" that specific frame
        cropRect = QRect(xPosition, 0, 128*4, 128*4);
        sheetPrefix = "Explosion_Button";
     }

    QPixmap spriteSheet = getSpriteSheet(sheetPrefix);


    // 3. Copy just that rectangle from the main sheet and apply it to the label
    targetLabel->setPixmap(spriteSheet.copy(cropRect));

    // 4. Advance to the next frame
    // 5. If we have shown all the frames, stop the timer and reset
    if (currentFrame < frames){
        QTimer::singleShot(duration, [=](){
            animate(frames, duration, targetLabel, isFlash ,explosion , currentFrame+1);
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
    //B__Button_label.png

}

void MainWindow::onPlayButtonClicked(int buttonID, bool isFlash = false)
{
    // if itri flashing frames is 14 else 4
    // if flashing time is 30 else 80
    int totalFrames = 4;
    int animationTime = 80;

    if (isFlash){
        totalFrames =14;
        animationTime = 30;
    }

    for (auto child : ui->groupBox_btn_labels->children()){
        if (getPrefix(child) == getPrefix(buttonIDs[buttonID])){
            animate(totalFrames, animationTime,(QLabel*) child, isFlash);
            break;
        }
    }
}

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
