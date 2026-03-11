/*
 * Authors: Benjamin Lingwall (lingbend) & Jorge Velazquez (TheFlawedDev)
 * https://github.com/UofU-CS3505/cs3505-assignment6-TheFlawedDev
 * 3/2026
 *
 * Simon Game.
 *
 * Creative element: custom button / bomb animations using frames, cropping, sprite sheets, and variable FPS.
 *
 */

#include "mainwindow.h"

#include "model.h"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);
  model *m = new model();
  MainWindow w{m, nullptr};
  m->init();
  w.show();
  return a.exec();
}
