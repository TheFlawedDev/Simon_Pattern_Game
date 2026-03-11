#ifndef MODEL_H
#define MODEL_H
#include <QObject>
class model: public QObject
{
    Q_OBJECT

public:
    /**
     * Constructs the model.
     * @param parent QObject
     */
    explicit model(QObject *parent = nullptr);
public:
    void init();
    int milliseconds;
public slots:
    void update(int ID);
    void updateDifficulty(QString mode);
    void startGame(bool);
signals:
    void updateCount(QString);
    void updatePercent(float);
    void setDifficultyOptions(QStringList);
    void buttonHighlights(int ID, float speedModifier);
    void disableButton(bool disabled);
    void setToastText(QString text);
    void setToastVisibility(bool enabled);
    void setStartingDifficulty(int);
    void disableStart(bool disabled);
    void endGame();
    void disableDifficultyOptions(bool);

private:
    // game Pattern sequence
    QVector<int> gamePattern;

    int id[2]{1,2};

    // current number of inputs
    int userInput;

    // game round number
    int currentRound;

    // game difficulty
    QStringList difOptions;

    // difficulty selection
    QString currentDifficulty;

    // modifier for speeding up game over time
    float speedModifier;


   //helper method
    // take in a string -> int (index)
    int difficultyToIndex(QString);

    // updates pattern
    void addOneToPattern();


    bool inputMatches(int index, int ID);

    void inputReceived(int);
    void showPattern();
    void loseGame();

    enum gamePhase {
        SHOW,
        RECEIVE,
    };

    gamePhase currentPhase;

    enum endState{
        NEW_WINDOW,
        RUNNING,
        LOST,
        WON
    };

    endState currentEndState;


};


#endif // MODEL_H
