/*
 * Authors: Benjamin Lingwall & Jorge Velazquez
 * 3/2026
 *
 * Simon Game.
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
