#include "model.h"

#include <iostream>
#include "QPushButton"
#include <QDebug>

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
                if (inputMatches(userInput, button)){
                    userInput++;
                    if (userInput + 1 == currentRound){
                        userInput = 0;
                        currentPhase = gamePhase::SHOW;
                    }
                }
                else{
                    userInput = 0;
                    currentEndState == endState::LOST;
                }
            case gamePhase::SHOW:

                break;
        }
    }

}

bool model::inputMatches(int index, std::intptr_t ID){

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
