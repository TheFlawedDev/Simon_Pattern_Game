#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"
#include <QPushButton>
#include <QTimer>
#include <QPixmap>
#include <string>
#include <QFontDatabase>
#include "animation.h"

MainWindow::MainWindow(model* m, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // initializing variables
    this->m = m;
    frameWidth = 32;       // The width of ONE frame (before scaling)
    frameHeight = 32;      // The height of ONE frame (before scaling)
    scaleFactor = 4;
    frameWidth *= scaleFactor;   // Now it's 128
    frameHeight *= scaleFactor;  // Now it's 128

    // initializing ui appearance

    // hides "toast" label
    ui->toastyLabel->setVisible(false);

    // load the font from Resources
    int fontId = QFontDatabase::addApplicationFont(":/resources/Retro_Gaming.ttf");
    QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).first();
    QFont pixelFont(fontFamily,35);
    // apply font to game counter label
    ui->CounterLabel->setFont(pixelFont);
    ui->toastyLabel->setFont(pixelFont);

    // Scales Bomb Image
    QPixmap scaled = getSpriteSheet("Bomb_Button_FlatButton");
    // Place it on Bomblabel
    ui->Bomb_Button_label->setPixmap(scaled);

    // initializing connections
    initializeButtons();
    initializeButtonLabels();
    initializeToast();
    initializeDropDown();
    initializeAnimations();

    //view to model
    // ability to start game
    connect(ui->pushButton_start, &QPushButton::clicked, m, &model::startGame);

    // model to view
    // countdown for number of buttons left to press
    connect(m, &model::updateCount, ui->CounterLabel, &QLabel::setText);

    // controls whether start button is pressable
    connect(m, &model::disableStart, ui->pushButton_start, &QLabel::setDisabled);

    // shows your progress in a round via number 1-100
    connect(m, &model::updatePercent, ui->progressBar, &QProgressBar::setValue);

    // sets bomb losing animation
    connect(m, &model::endGame, this, &MainWindow::gameEndingAnimation);
}

void MainWindow::initializeToast(){
    // sets messages like loss messages
    connect(m, &model::setToastText, ui->toastyLabel, &QLabel::setText);

    // shows or hides the message above
    connect(m, &model::setToastVisibility, ui->toastyLabel, &QLabel::setVisible);
}

void MainWindow::initializeDropDown(){
    // ability to set difficulty
    connect(ui->comboBox, &QComboBox::textActivated, m, &model::updateDifficulty);

    // set box options
    connect(m, &model::setDifficultyOptions, this, [=](QStringList options){updateGameDifficulty(options);});

    // sets drop down's initial difficulty
    connect(m, &model::setStartingDifficulty, ui->comboBox, &QComboBox::setCurrentIndex);

    // allows model to disable/enable drop down
    connect(m, &model::disableDifficultyOptions, ui->comboBox, &QComboBox::setDisabled);
}

void MainWindow::initializeAnimations(){
    // initialize button animations
    for (auto child : ui->groupBox_btn_labels->children()){
        // press animations
        // gets the identifier for which button this is
        QString prefix = QString::fromStdString(getPrefix(child));
        animations[prefix] = new Animation(prefix, prefix + "_FlatButton", (QLabel*) child, 4, 80);

        // flash animations

        animations[prefix+"_Flash"] = new Animation(prefix+"_Flash", prefix + "_FlatButton", (QLabel*) child, 14, 30);
    }

    animations["Explosion_Button"] = new Animation("Explosion_Button", "Bomb_Button_FlatButton", ui->Bomb_Button_label, 23, 50);



}

void MainWindow::gameEndingAnimation(){
    animations["Explosion_Button"]->animate();
}

void MainWindow::buttonFlashes(int ID){
    onPlayButtonClicked(ID, true);
}

void MainWindow::initializeButtons(){
    // initial ID
    int index = 1;
    for (auto child : ui->groupBox->children()){
        // saves uid for button
        buttonIDs[index] = (QPushButton*) child;
        // allows lookup of id using button ptr
        reverseButtonIDs[(QPushButton*) child] = index;
        // allows model to detect button click with its id (ie. the model knows a player pressed a specific button)
        connect((QPushButton*) child, &QPushButton::clicked, m, [=](bool _){m->update(index);}); // can capture button name
        // allows the model to disable/enable pressing a button
        connect(m, &model::disableButton, (QPushButton*) child, &QPushButton::setDisabled);
        // button animations
        connect((QPushButton*) child, &QPushButton::clicked, this, [=](){onPlayButtonClicked(reverseButtonIDs.at((QPushButton*) child), false); });
        index++;
    }
}

void MainWindow::initializeButtonLabels(){
    // showing what buttons are in the pattern
    connect(m, &model::buttonHighlights, this, &MainWindow::buttonFlashes);

    for (auto child : ui->groupBox_btn_labels->children()){
        // gets the identifier for which button this is
        QString prefix = QString::fromStdString(getPrefix(child));
        // uses the identifier to get that button's specific static sprite
        QPixmap flatButton = getSpriteSheet(prefix + "_FlatButton");
        // sets the button's static sprite
        ((QLabel*) child)->setPixmap(flatButton);
    }
}

void MainWindow::resetButtonLabel(QLabel *targetLabel){
    targetLabel->clear();
    QString imagePrefix = QString::fromStdString(getPrefix(targetLabel));

    QPixmap image = getSpriteSheet(imagePrefix + "_FlatButton");
    targetLabel->setPixmap(image);
}

// gets the string identifier for the images/animations associated with a label
std::string MainWindow::getPrefix(QObject* obj){
    std::string name = obj->objectName().toStdString();
    int prefixIdentifierIndex = name.find("_Button"); // index of "_" in first occurance of "_Button"
    return name.substr(0, prefixIdentifierIndex + 7); // returns first character through "n" in "_Button"
}

void MainWindow::onPlayButtonClicked(int buttonID, bool isFlash = false)
{

    for (auto child : ui->groupBox_btn_labels->children()){
        if (getPrefix(child) == getPrefix(buttonIDs[buttonID])){
            if (isFlash){
                animations[QString::fromStdString(getPrefix(child)) + "_Flash"]->animate();
            }
            else {
                animations[QString::fromStdString(getPrefix(child))]->animate();
            }
            break;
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
    qDebug() << "updateGameDifficulty was called";
    ui->comboBox->clear();

    ui->comboBox->insertItems(0, difficulty);
}

MainWindow::~MainWindow()
{
    for (auto [name, animation] : animations){
        delete animation;
    }
    delete ui;
}
