#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpinBox>
#include <QMessageBox>
#include <QTimer>
#include <QFrame>
#include <QSlider>
#include <QAction>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

QT_CHARTS_USE_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void goToStep2();
    void goToStep3();
    void handleStep3Input(int value);
    void handleStep4Input(int value);
    void handleStep5Input(int value);
    void showAlert();
    void toggleFullScreen(); // 新增：切换全屏模式

private:
    // 主控件
    QStackedWidget *stackedWidget;

    // 步骤1页面
    QWidget *createStep1Widget();
    QPushButton *completeBtn1;

    // 步骤2页面
    QWidget *createStep2Widget();
    QPushButton *completeBtn2;

    // 步骤3页面
    QWidget *createStep3Widget();
    QSpinBox *pressureInput3;
    QProgressBar *progressBar3;

    // 步骤4页面
    QWidget *createStep4Widget();
    QSpinBox *pressureInput4;
    QProgressBar *progressBar4;

    // 步骤5页面
    QWidget *createStep5Widget();
    QSpinBox *pressureInput5;
    QChartView *chartView;
    QLineSeries *series;
    QChart *chart;
    QValueAxis *axisX;
    QValueAxis *axisY;

    // 数据
    int initialValue;
    QList<QPointF> pressureData;
    int dataPointCounter;
};

#endif // MAINWINDOW_H
