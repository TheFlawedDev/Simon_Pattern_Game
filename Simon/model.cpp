#include "model.h"

#include <iostream>
#include "QPushButton"
#include <QDebug>

model::model(QObject *parent) {
    difOptions = {"easy", "medium", "hard"};
    currentDifficulty = "easy";

}
void model::update(bool p){
    auto button = sender();
    qDebug() << ((QPushButton*)button)->objectName().toStdString();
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
