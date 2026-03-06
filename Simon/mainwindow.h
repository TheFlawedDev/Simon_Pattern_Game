#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model.h"
#include <map>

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
    // void buttonFlashes(int ID, float seconds);
    // void updateCounter(QString newValue); // can be replaced with preset
    // void changeButtonLock(int ID, bool locked); // can be replaced with preset
    // void setDifficultyOptions(QList<QString> options); // can be replaced with preset
    // void displayMessage(QString message, float seconds); // maybe can be replaced with presets for hide, dispaly, and set text
signals:
//     void buttonPressed(int ID); // can be replaced with preset
    // void selectDifficultyOption(QString option);


private:
    Ui::MainWindow *ui;
    // QPixmap spriteSheet;
    QTimer *animationTimer;
    model* m;
    QPixmap scaled;

    float scaleFactor;
    int currentFrame;
    int totalFrames;
    int frameWidth;
    int frameHeight;

    void initializeTimers();
    void initializeButtons();
    QPixmap getSpriteSheet(QString sheetName);
};
#endif // MAINWINDOW_H
