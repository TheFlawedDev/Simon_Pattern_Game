/*
 * Authors: Benjamin Lingwall & Jorge Velazquez
 * 3/2026
 *
 * Represents an individual animation.
 *
 */

#include "animation.h"
#include <QLabel>
#include <QTimer>

Animation::Animation(QString fileName, QString baseFileName, QLabel *targetLabel, int frames, int duration, QObject *parent) {
    QPixmap* rawSheet = new QPixmap(":/assets/"+fileName+".png");
    this->frames = frames;
    this->duration = duration;
    frameWidth = rawSheet->width() * 4 / frames;
    frameHeight = rawSheet->height() * 4;
    spriteSheet = new QPixmap(rawSheet->scaled(rawSheet->width() * 4,
                                               rawSheet->height() * 4,
                                               Qt::KeepAspectRatio,
                                               Qt::FastTransformation));
    this->targetLabel = targetLabel;
    QPixmap* rawBase = new QPixmap(":/assets/"+baseFileName + ".png");
    baseSprite = new QPixmap(rawBase->scaled(rawBase->width() * 4,
                                             rawBase->height() * 4,
                                             Qt::KeepAspectRatio,
                                             Qt::FastTransformation));
}

Animation::~Animation() {
    for (auto timer : timers){
        delete timer;
    }
    timers.clear();
}

void Animation::animate(int currentFrame, float speedModifier) {

    if (currentFrame == 0){
        for (auto timer : timers){
            delete timer;
        }
        timers.clear();
    }

    // 1. Calculate where on the sheet the current frame is located
    int xPosition = currentFrame * frameWidth;

    // 2. Define a rectangle to "crop" that specific frame
    QRect cropRect(xPosition, 0, frameWidth, frameHeight);

    // 3. Copy just that rectangle from the main sheet and apply it to the label
    targetLabel->setPixmap(spriteSheet->copy(cropRect));

    // Recursively advances to the next frame using the currentFrame parameter
    if (currentFrame < frames) {
        QTimer* timer = new QTimer(this);
        timer->setSingleShot(true);
        timer->setInterval(duration*speedModifier);
        connect(timer, &QTimer::timeout, this, [=]() {
            animate(currentFrame+1, speedModifier);
        });
        timers.push_back(timer);
        timer->start();
    }
    else {
        // Base case resets to static image
        targetLabel->setPixmap(*baseSprite);
    }
}
