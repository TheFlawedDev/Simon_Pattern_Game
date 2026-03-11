/*
 * Authors: Benjamin Lingwall & Jorge Velazquez
 * 3/2026
 *
 * Represents Model for Simon Game.
 *
 */

#include "model.h"

#include "QPushButton"
#include <QTimer>
model::model(QObject *parent) {
    difOptions = {"Easy", "Medium", "Hard"};
    currentDifficulty = "Easy";
    milliseconds = 850;
    currentPhase = gamePhase::SHOW;
    currentEndState = endState::NEW_WINDOW;
    userInputIndex = 0;
    speedModifier = 1;
}
void model::update(int ID) {
    if (currentEndState != endState::RUNNING) {
        return;
    }
    else {
        if (currentPhase == RECEIVE) {
            inputReceived(ID);
        }
        if (currentPhase == SHOW) {
            emit updateCount(QString::number(0));
            emit updatePercent(100);
            showPattern();
            QTimer::singleShot((currentRound) * milliseconds * speedModifier, [=]() {
                emit updateCount(QString::number(currentRound - 1));
                emit updatePercent(0);
            });
            speedModifier *= .9;
        }
        else if (currentPhase == RECEIVE) {
            emit updateCount(QString::number(currentRound - userInputIndex - 1));
            emit updatePercent(100 * userInputIndex / float(currentRound - 1));
        }
    }

    // if user lost
    if(currentEndState == endState::LOST) {
        loseGame();
    }
}

void model::loseGame() {
    // reset game pattern to 0
    gamePattern.clear();

    // emit a signal that triggers message in the View
    emit setToastVisibility(true);
    emit setToastText("You son of a motherless goat!");
    emit disableStart(false);
    emit endGame();
    emit disableDifficultyOptions(false);
}

void model::startGame(bool _){
    // when game restart set toast to false.
    gamePattern.clear();

    // emit a signal that triggers message in the View
    emit setToastVisibility(false);

    userInputIndex = 0 ;

    currentPhase = SHOW;
    currentEndState = RUNNING;
    currentRound = 1;
    emit disableStart(true);
    emit disableDifficultyOptions(true);
    update(-1);
}

void model::inputReceived(int button) {
    if (inputMatches(userInputIndex, button)) {
        userInputIndex++;
        if (userInputIndex + 1 == currentRound) {
            userInputIndex = 0;
            currentPhase = gamePhase::SHOW;
        }
    }
    else {
        userInputIndex = 0;
        currentEndState = endState::LOST;
    }
}

bool model::inputMatches(int index, int ID) {
    return gamePattern.at(index) == ID;
}

void model::showPattern() {
    // pick a number at random from id
    int randNum = rand() % 2;
    randNum++;

    // place that number into gamePattern
    gamePattern.append(randNum);

    // disable user input befor showing pattern
    emit disableButton(true);

    //emit a signal 'buttonHighlights' (connect this signal to View add ids to the view)
    int index = 1;
    for (int e : gamePattern) {
        QTimer::singleShot(index++ * milliseconds * speedModifier, [=]() {emit buttonHighlights(e, speedModifier);});
    }

    // reset the state back to recieve
    currentPhase = RECEIVE;

    QTimer::singleShot((index)*milliseconds*speedModifier, [=]() {emit disableButton(false);});
    // enable buttons
    // emit disableButton(false);
    currentRound++;
}

void model::updateDifficulty(QString mode) {
    currentDifficulty = mode;

    if(mode == "Easy") {
        milliseconds = 850;
    }
    else if(mode == "Medium") {
        milliseconds = 650;
    }
    else {
        milliseconds = 520;
    }
}

int model::difficultyToIndex(QString difficulty) {
    return difOptions.lastIndexOf(difficulty);
}
void model::init(){
    emit model::setDifficultyOptions(difOptions);
    emit model::setStartingDifficulty(difficultyToIndex(currentDifficulty));
}
