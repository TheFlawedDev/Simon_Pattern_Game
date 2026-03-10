#include "model.h"

#include "QPushButton"
#include <QDebug>
#include <QTimer>
model::model(QObject *parent) {
    difOptions = {"easy", "medium", "hard"};
    currentDifficulty = "easy";
    currentPhase = gamePhase::SHOW;
    currentEndState = endState::NEW_WINDOW;
    userInput = 0;
}
void model::update(int ID){
    qDebug() << ID;

    if (currentEndState != endState::RUNNING){
        return;
    }
    else {
        if (currentPhase == RECEIVE){
            inputReceived(ID);
        }
        if (currentPhase == SHOW){
            emit updateCount(QString::number(0));
            emit updatePercent(100);
            showPattern();
            QTimer::singleShot((currentRound)*850, [=](){
                emit updateCount(QString::number(currentRound-1));
                emit updatePercent(0);
            });
        }
        else if (currentPhase == RECEIVE){
            emit updateCount(QString::number(currentRound - userInput - 1));
            emit updatePercent(100*(userInput + 1) / float(currentRound));
            // qDebug() << "userinput" << userInput + 1 << "currentRound" << currentRound << "output" << ((userInput + 1) / float(currentRound));
        }
    }

    // if user lost
    if(currentEndState == endState::LOST){
        loseGame();
    }
    // if user wins (optional)



}

void model::loseGame() {
    // reset game pattern to 0
    gamePattern.clear();

    // emit a signal that triggers message in the View
    emit setToastVisibility(true);
    emit setToastText("You son of a motherless goat!");
    emit disableStart(false);
    emit endGame();
}

void model::startGame(bool _){
    // when game restart set toast to false.
    gamePattern.clear();

    // emit a signal that triggers message in the View
    emit setToastVisibility(false);

    userInput = 0 ;

    currentPhase = SHOW;
    currentEndState = RUNNING;
    currentRound = 1;
    emit disableStart(true);
    // disable the start button
        // emit a signal that disables it
    //
    update(-1);
}

// input+1 / currentRound

// send curentround to the View [3]


void model::inputReceived(int button){
    if (inputMatches(userInput, button)){
        userInput++;
        if (userInput + 1 == currentRound){
            userInput = 0;
            currentPhase = gamePhase::SHOW;
        }
    }
    else{
        userInput = 0;
        currentEndState = endState::LOST;
    }
}

bool model::inputMatches(int index, int ID){
    return gamePattern.at(index) == ID;
}
void model::showPattern(){
    // pick a number at random from id
    int randNum = rand() % 2;
    randNum++;

    // place that number into gamePattern
    gamePattern.append(randNum);

    // disable user input befor showing pattern
    emit disableButton(true);

    //emit a signal 'buttonHighlights' (connect this signal to View add ids to the view)
    int index = 1;
    int milliseconds = 850;
    for (int e : gamePattern){
        QTimer::singleShot(index++*milliseconds, [=](){emit buttonHighlights(e);});
        // emit buttonHighlights(e);
    }

    // reset the state back to recieve
    currentPhase = RECEIVE;

    // enable buttons
    emit disableButton(false);
    currentRound++;
}

void model::updateDifficulty(QString mode){
    currentDifficulty = mode;
}

int model::difficultyToIndex(QString difficulty){
    return difOptions.lastIndexOf(difficulty);
}
void model::init(){
    emit model::setDifficultyOptions(difOptions);
    emit model::setStartingDifficulty(difficultyToIndex(currentDifficulty));
}
// Game Core
// how the changes the views state at any give time.
// How do we manage the game loop.
    // - in the model?
        // - user input validation
            // if user gets sequence correct dont end the game
            // dont trigger any slot in view that start the game over.
        // - Can we use a loop or state-machine
            // STATEMACHINE woohoo

    // - OR in the view?
        // -
// Meet at 6PM Friday

//we must know how long the flashing animation takes before we emit another flash for the next pattern.
// reason: The its the models turn to show it will trigger the flashing animation but their is nothing to tell
// the view that an animation is done, so two flashing animation can be triggered at the same time.
