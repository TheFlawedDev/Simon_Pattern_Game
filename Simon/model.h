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
};


#endif // MODEL_H
