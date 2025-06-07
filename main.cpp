#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    
    MainWindow w;
    // 不需要单独调用show()，因为MainWindow构造函数中已经调用了showMaximized()
    
    return QApplication::exec();
}
