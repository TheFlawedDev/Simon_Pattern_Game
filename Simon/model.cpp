#include "model.h"

#include <iostream>
#include "QPushButton"
#include <QDebug>

model::model(QObject *parent) {

}
void model::update(bool p){
    auto button = sender();
    qDebug() << ((QPushButton*)button)->objectName().toStdString();
}
void model::updateDifficulty(QString mode){
}
