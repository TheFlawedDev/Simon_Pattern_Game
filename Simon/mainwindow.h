#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model.h"
#include <map>
#include <QPushButton>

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
    void onPlayButtonClicked(int);
    void updateSpriteFrame(int);
    void updateGameDifficulty(QStringList);
    void buttonFlashes(int ID);
    // void displayMessage(QString message, float seconds); // maybe can be replaced with presets for hide, dispaly, and set text

private:
    Ui::MainWindow *ui;
    QTimer *animationTimer;
    model* m;
    QPixmap scaled;

    float scaleFactor;
    int currentFrame;
    int totalFrames;
    int frameWidth;
    int frameHeight;
    std::map<int, QPushButton*> buttonIDs;

    void initializeTimers();
    void initializeButtons();
    QPixmap getSpriteSheet(QString sheetName);
};
#endif // MAINWINDOW_H
