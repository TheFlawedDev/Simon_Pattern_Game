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


};


#endif // MODEL_H
