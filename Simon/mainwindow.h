#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model.h"
#include "animation.h"
#include <map>
#include <QPushButton>
#include <QLabel>
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(model* m,QWidget *parent = nullptr);
    ~MainWindow();
public slots:
    void onPlayButtonClicked(int, bool);
    // void updateSpriteFrame(int);
    void updateGameDifficulty(QStringList);
    void buttonFlashes(int ID, float speedModifier);
    void gameEndingAnimation();
    // void displayMessage(QString message, float seconds); // maybe can be replaced with presets for hide, dispaly, and set text

private:
    Ui::MainWindow *ui;
    QTimer *animationTimer;
    model* m;
    QPixmap scaled;
    std::map<QString, Animation*> animations;

    float scaleFactor;
    int currentFrame;
    int frameWidth;
    int frameHeight;
    std::map<int, QPushButton*> buttonIDs;
    std::map<QPushButton*, int> reverseButtonIDs;
    // std::map<QLabel*, QString> buttonPrefixes;
    // QStringList buttonPNGPrefixes;

    void initializeTimers();
    void initializeButtons();
    QPixmap getSpriteSheet(QString sheetName);

    void resetButtonLabel(QLabel *targetLabel);
    void initializeSpriteSheets();
    void initializeButtonLabels();
    void initializeDropDown();
    void initializeToast();
    void initializeAnimations();

    std::string getPrefix(QObject* obj);
};
#endif // MAINWINDOW_H
