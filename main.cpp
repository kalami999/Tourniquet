/// Includes the QApplication header for managing GUI application.
#include <QApplication>
/// Includes the MainWindow header for the main application window.
#include "mainwindow.h"

/**
 * @brief The main function of the application.
 * @param argc The number of command-line arguments.
 * @param argv The array of command-line arguments.
 * @return The exit status of the application.
 */
int main(int argc, char *argv[]) {
    /// Creates a QApplication instance.
    QApplication a(argc, argv);
    
    /// Creates an instance of the MainWindow.
    MainWindow w;
    /// The show() method is not called here because showMaximized() is called in MainWindow's constructor.
    // 不需要单独调用show()，因为MainWindow构造函数中已经调用了showMaximized() (Original comment: No need to call show() separately, because showMaximized() is called in the MainWindow constructor)
    
    /// Enters the Qt event loop and returns the exit code when the application quits.
    return QApplication::exec();
/// Ends the main function.
}
