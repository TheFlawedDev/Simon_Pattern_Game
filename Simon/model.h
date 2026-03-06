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
};


#endif // MODEL_H
