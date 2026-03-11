/*
 * Authors: Benjamin Lingwall & Jorge Velazquez
 * 3/2026
 *
 * Represents the View/Controller for Simon Game, connects them to the Model.
 *
 */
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
    /* @brief Triggers the button clicking animation.
     *
     * @param int the button ID
     * @param bool true if button flashing else false.
     * @param float millisecond duration multiplicative modifier
     */
    void onPlayButtonClicked(int, bool, float);

    /* @brief Updates UI comboBox options
     *
     * @param difficulty list of items to be added.
     */
    void updateGameDifficulty(QStringList difficulty);

    /* @brief Triggers buttons with ID to flash.
     *
     * @param ID button
     * @param speedModifier speed animation
     */
    void buttonFlashes(int ID, float speedModifier);

    /* @breif Triggers bomb png explosion
     */
    void gameEndingAnimation();

private:
    // Build in Qt Object
    Ui::MainWindow *ui;
    // Model object reference
    model* m;
    // Associates filename with animation object
    std::map<QString, Animation*> animations;
    // scales images
    float scaleFactor;
    // Associates button ID's to a button in the UI
    std::map<int, QPushButton*> buttonIDs;
    // Associates UI button to button ID's
    std::map<QPushButton*, int> reverseButtonIDs;

    /* @brief Connects button signals and slots to the view.
     * Associates the buttons with ID's.
     */
    void initializeButtons();

    /* @brief Retrieves png path and returns the image.
     *
     * @param sheetName png name
     * @returns QPixmap image
     */
    QPixmap getSpriteSheet(QString sheetName);

    /* @brief Sets buttons back to default image.
     *
     * @param targetLabel ui label that represents the button.
     */
    void resetButtonLabel(QLabel *targetLabel);

    /* @brief Sets the default image to labels and connects the flash
     * signal from the model to buttonFlashes slot.
     */
    void initializeButtonLabels();

    /* @brief Fills the comboBox options with the models defined options.
     */
    void initializeDropDown();

    /* @brief Connects models signal to trigger losing text in the UI.
     */
    void initializeToast();

    /* @brief Stores Animations objects in 'animation' map.
     */
    void initializeAnimations();

    /* @brief Gets the string identifier for the images/animations associated with a label
     */
    std::string getPrefix(QObject* obj);
};
#endif // MAINWINDOW_H
