/*
 * Authors: Benjamin Lingwall & Jorge Velazquez
 * 3/2026
 *
 * Represents Model for Simon Game.
 *
 */

#ifndef MODEL_H
#define MODEL_H
#include <QObject>
class model: public QObject
{
    Q_OBJECT

public:

    /* Constructs the model.
     * @param parent QObject
     */
    explicit model(QObject *parent = nullptr);

public:

    /* @brief initializes difficulty options and display in view
     */
    void init();

    // Base number of milliseconds for 1 button flash
    int milliseconds;
public slots:

    /* @brief Runs 1 loop of the game loop.
     * This includes validating user button presses,
     * updating the game pattern,
     * signaling the view to show the pattern,
     * and signaling the view to update the progress bar and counter.
     * @param ID the identifier for the button pressed
      */
    void update(int ID);

    /* @brief Updates the difficulty in the model.
     * This includes the milliseconds and currentDifficulty variables.
     * @param mode the difficulty to set the model to
     */
    void updateDifficulty(QString mode);

    /* @brief Resets the game state and starts
     * the first game loop iteration.
     * @param _ not used (from QT)
     */
    void startGame(bool _);

signals:
    /* @brief Signals the counter to update.
     * @param The new counter value.
     */
    void updateCount(QString);

    /* @brief Signals the progress bar to update.
     * @param The new progress bar value.
     */
    void updatePercent(float);

    /* @brief Sets the comboBox's difficulty options.
     * @param The list of difficulty options.
     */
    void setDifficultyOptions(QStringList);

    /* @brief Causes a button to flash.
     * @param ID The ID of the button to flash.
     * @param speedModifier The rate at which
     * the flash should be quickened
     */
    void buttonHighlights(int ID, float speedModifier);

    /* @brief Disables or enables all buttons
     * @param disabled if true disables, else enables
     */
    void disableButton(bool disabled);

    /* @brief Sets the view's "toast"'s text.
     * @param text The text to set the toast to.
     */
    void setToastText(QString text);

    /* @brief Sets the view's "toast"'s visibility.
     * @param enabled If true it is visible, else it is hidden
     */
    void setToastVisibility(bool enabled);

    /* @brief Sets the index of the selected difficulty
     * in the view on first load.
     * @param The index of the starting difficulty.
     */
    void setStartingDifficulty(int);

    /* @brief Disables or enables the start button.
     * @param disabled. If true is disabled else enabled.
     */
    void disableStart(bool disabled);

    /* @brief Signals the view that the game ended.
     */
    void endGame();

    /* @brief Disables/Enables choosing difficulty options
     * in the view.
     * @param If true combobox is disabled, else enabled.
     */
    void disableDifficultyOptions(bool);

private:
    // game Pattern sequence of button ID's
    QVector<int> gamePattern;

    // Array of ID options
    int id[2]{1,2};

    // current number of inputs
    int userInputIndex;

    // current game round number
    int currentRound;

    // game difficulty list
    QStringList difOptions;

    // current difficulty selection
    QString currentDifficulty;

    // modifier for speeding up game over time
    // (.9 is 10% less milliseconds between flashes, etc).
    float speedModifier;

    /* @brief Helper method to convert a difficulty QString
     * to its corresponding index.
     * @param difficulty Difficulty to convert.
     * @returns Index of the difficulty.
     */
    int difficultyToIndex(QString difficulty);

    /* @brief Helper method to check if the index + 1'th
     * user input was the right button
     * @param index The index of the user's input.
     * @param ID The button ID pressed.
     * @returns Whether the input was correct.
     */
    bool inputMatches(int index, int ID);

    /* @brief Helper method to to handle receiving user input.
     * Changes state to SHOW after all input is received for round.
     * Changes state to LOST if user entered wrong input.
     */
    void inputReceived(int);

    /* @brief Helper method to increment and display
     * the next, larger pattern in the game.
     */
    void showPattern();

    /* @brief Helper method to handle losing the game.
     * Signals to display loss message and enable start button.
     * difficulty combobox.
     */
    void loseGame();

    // enum for currently running game state
    enum gamePhase {
        SHOW,
        RECEIVE,
    };

    // current gamePhase
    gamePhase currentPhase;

    // meta game state
    enum endState{
        NEW_WINDOW,
        RUNNING,
        LOST,
    };

    // current endState
    endState currentEndState;
};

#endif // MODEL_H
