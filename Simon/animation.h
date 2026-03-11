#ifndef ANIMATION_H
#define ANIMATION_H

#include <QObject>
#include <QLabel>
#include <vector>


class Animation : public QObject
{
public:
    explicit Animation(QString fileName, QString baseFileName, QLabel *targetLabel, int frames, int duration, QObject *parent = nullptr);
    void animate(int currentFrame = 0);
    ~Animation();
private:
    int duration;
    int frames;
    int frameWidth;
    int frameHeight;
    QPixmap* spriteSheet;
    QLabel* targetLabel;
    QPixmap* baseSprite;
    std::vector<QTimer*> timers;
    QTimer* deletionTimer;
};

#endif // ANIMATION_H
