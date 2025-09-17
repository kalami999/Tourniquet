/// Start of the header guard for MainWindow.
#ifndef MAINWINDOW_H
/// Defines the header guard for MainWindow.
#define MAINWINDOW_H

/// Includes QMainWindow for the main application window.
#include <QMainWindow>
/// Includes QStackedWidget for managing different pages or screens.
#include <QStackedWidget>
/// Includes QLabel for displaying text or images.
#include <QLabel>
/// Includes QPushButton for command buttons.
#include <QPushButton>
/// Includes QLineEdit for single-line text input (though not used directly as a member, it's a common UI element).
#include <QLineEdit>
/// Includes QProgressBar for displaying progress.
#include <QProgressBar>
/// Includes QVBoxLayout for arranging widgets vertically.
#include <QVBoxLayout>
/// Includes QHBoxLayout for arranging widgets horizontally.
#include <QHBoxLayout>
/// Includes QSpinBox for integer input.
#include <QSpinBox>
/// Includes QMessageBox for displaying message boxes.
#include <QMessageBox>
/// Includes QTimer for creating timers.
#include <QTimer>
/// Includes QFrame for creating frames or panels.
#include <QFrame>
/// Includes QSlider for creating slider controls.
#include <QSlider>
/// Includes QAction for actions that can be triggered by menus, toolbars, or shortcuts.
#include <QAction>
/// Includes QChartView for displaying charts.
#include <QtCharts/QChartView>
/// Includes QLineSeries for creating line series in charts.
#include <QtCharts/QLineSeries>
/// Includes QValueAxis for creating value axes in charts.
#include <QtCharts/QValueAxis>

/// Uses the Qt Charts namespace.
QT_CHARTS_USE_NAMESPACE

/**
 * @brief The MainWindow class provides the main application window and user interface.
 *
 * It manages different steps of a tourniquet application guide using a QStackedWidget.
 * It also handles user input, progress display, and pressure monitoring with a chart.
 */
class MainWindow : public QMainWindow
{
    /// Enables Qt's meta-object system (for signals, slots, etc.).
    Q_OBJECT

/// Public members of the MainWindow class.
public:
    /**
     * @brief Constructor for the MainWindow.
     * @param parent The parent widget, default is nullptr.
     */
    MainWindow(QWidget *parent = nullptr);
    /**
     * @brief Destructor for the MainWindow.
     */
    ~MainWindow();

/// Private slots of the MainWindow class, connected to signals from UI elements or timers.
private slots:
    /**
     * @brief Slot to navigate to step 2 of the guide.
     */
    void goToStep2();
    /**
     * @brief Slot to navigate to step 3 of the guide.
     */
    void goToStep3();
    /**
     * @brief Slot to handle input changes for step 3 (pressure input).
     * @param value The new pressure value from the input field.
     */
    void handleStep3Input(int value);
    /**
     * @brief Slot to handle input changes for step 4 (pressure input).
     * @param value The new pressure value from the input field.
     */
    void handleStep4Input(int value);
    /**
     * @brief Slot to handle input changes for step 5 (pressure input and monitoring).
     * @param value The new pressure value from the input field.
     */
    void handleStep5Input(int value);
    /**
     * @brief Slot to show an alert message box.
     */
    void showAlert();
    /**
     * @brief Slot to toggle between full-screen and maximized window mode.
     */
    void toggleFullScreen(); // 新增：切换全屏模式 (Original comment: New: toggle full-screen mode)

/// Private members of the MainWindow class.
private:
    /// Main widget to hold different step pages.
    QStackedWidget *stackedWidget;

    /// Creates the widget for step 1.
    QWidget *createStep1Widget();
    /// Button to complete step 1.
    QPushButton *completeBtn1;

    /// Creates the widget for step 2.
    QWidget *createStep2Widget();
    /// Button to complete step 2.
    QPushButton *completeBtn2;

    /// Creates the widget for step 3.
    QWidget *createStep3Widget();
    /// SpinBox for pressure input in step 3.
    QSpinBox *pressureInput3;
    /// ProgressBar for displaying pressure in step 3.
    QProgressBar *progressBar3;

    /// Creates the widget for step 4.
    QWidget *createStep4Widget();
    /// SpinBox for pressure input in step 4.
    QSpinBox *pressureInput4;
    /// ProgressBar for displaying pressure in step 4.
    QProgressBar *progressBar4;

    /// Creates the widget for step 5.
    QWidget *createStep5Widget();
    /// SpinBox for pressure input in step 5.
    QSpinBox *pressureInput5;
    /// ChartView for displaying the pressure chart in step 5.
    QChartView *chartView;
    /// LineSeries for the pressure data in the chart.
    QLineSeries *series;
    /// The chart object itself.
    QChart *chart;
    /// X-axis for the chart.
    QValueAxis *axisX;
    /// Y-axis for the chart.
    QValueAxis *axisY;

    /// Stores the initial pressure value for monitoring in step 5.
    int initialValue;
    /// Stores the pressure data points for the chart.
    QList<QPointF> pressureData;
    /// Counter for data points added to the chart.
    int dataPointCounter;
/// Ends the MainWindow class definition.
};

/// End of the header guard for MainWindow.
#endif // MAINWINDOW_H
