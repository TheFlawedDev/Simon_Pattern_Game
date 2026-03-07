#include "model.h"

#include <iostream>
#include "QPushButton"
#include <QDebug>
#include <random>

model::model(QObject *parent) {
    difOptions = {"easy", "medium", "hard"};
    currentDifficulty = "easy";
    currentPhase = gamePhase::SHOW;
    currentEndState = endState::NEW_WINDOW;
    userInput = 0;

}
void model::update(bool p){
    std::intptr_t button = (std::intptr_t) sender();
    qDebug() << ((QPushButton*)button)->objectName().toStdString();

    if (currentEndState != endState::RUNNING){
        return;
    }
    else {
        switch(currentPhase){
            case gamePhase::RECEIVE:
            inputReceived(button);

            case gamePhase::SHOW:
            showPattern();
            break;
        }
    }

    // if user lost
    if(currentEndState == endState::LOST){
        // reset game pattern to 0
        gamePattern.clear();

        // emit a signal that triggers message in the View
        emit setToastVisibility(true);
        emit setToastText("You son of a motherless goat!");
    }

    // if user wins (optional)

    // when game restart set toast to false.

}

void model::startGame(){
    // when game restart set toast to false.
    gamePattern.clear();

    // emit a signal that triggers message in the View
    emit setToastVisibility(false);

    userInput = 0 ;

    currentPhase = SHOW;
    currentEndState = RUNNING;
    currentRound = 1;
    // disable the start button
        // emit a signal that disables it
    //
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

bool model::inputMatches(int index, std::intptr_t ID){

}
void model::showPattern(){
    // pick a number at random from id
    int randNum = rand() % 2;
    randNum++;

    // place that number into gamePattern
    gamePattern.append(randNum);

    // disable user input befor showing pattern
    for( int b : id){
        emit disableButton(b);
    }

    //emit a signal 'buttonHighlights' (connect this signal to View add ids to the view)
    for (int e : gamePattern){
        emit buttonHighlights(e);
    }

    // reset the state back to recieve
    // enable buttons
}

void model::updateDifficulty(QString mode){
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
