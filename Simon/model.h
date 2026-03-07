#ifndef MODEL_H
#define MODEL_H
#include <QObject>
class model: public QObject
{
    Q_OBJECT

public:
    /**
     * Constructs the model, initializing the number of cats.
     * @param parent QObject
     */
    explicit model(QObject *parent = nullptr);
public:
    void init();
public slots:
    void update(bool p);
    void updateDifficulty(QString mode);
    void startGame();
signals:
    void updateCount(QString);
    void setDifficultyOptions(QStringList);
    void buttonHighlights(int ID);
    void disableButton(bool disabled);
    void setToastText(QString text);
    void setToastVisibility(bool enabled);
    void setStartingDifficulty(int);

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
   //helper method
    // take in a string -> int (index)
    int difficultyToIndex(QString);

    // updates pattern
    void addOneToPattern();


    bool inputMatches(int index, std::intptr_t ID);

    void inputReceived(int);
    void showPattern();

    enum gamePhase {
        SHOW,
        RECEIVE,
        CHECK,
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
