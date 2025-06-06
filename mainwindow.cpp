#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), initialValue(0), dataPointCounter(0)
{
    // 设置窗口标题和大小
    setWindowTitle("止血带操作引导程序");
    resize(800, 600);
    
    // 创建堆叠窗口部件
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);
    
    // 创建并添加各步骤页面
    stackedWidget->addWidget(createStep1Widget());
    stackedWidget->addWidget(createStep2Widget());
    stackedWidget->addWidget(createStep3Widget());
    stackedWidget->addWidget(createStep4Widget());
    stackedWidget->addWidget(createStep5Widget());
    
    // 显示第一个页面
    stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
}

// 创建步骤1页面 - 展开止血带
QWidget *MainWindow::createStep1Widget()
{
    QWidget *widget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(widget);
    
    // 标题
    QLabel *titleLabel = new QLabel("展开止血带");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; margin-bottom: 20px;");
    layout->addWidget(titleLabel);
    
    // 图片
    QLabel *imageLabel = new QLabel();
    imageLabel->setPixmap(QPixmap(":/images/step1.png").scaled(400, 300, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(imageLabel);
    
    // 按钮
    completeBtn1 = new QPushButton("已完成");
    completeBtn1->setFixedSize(150, 40);
    connect(completeBtn1, &QPushButton::clicked, this, &MainWindow::goToStep2);
    
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(completeBtn1);
    btnLayout->addStretch();
    
    layout->addLayout(btnLayout);
    layout->addStretch();
    
    return widget;
}

// 创建步骤2页面 - 固定止血带
QWidget *MainWindow::createStep2Widget()
{
    QWidget *widget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(widget);
    
    // 标题
    QLabel *titleLabel = new QLabel("固定止血带");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; margin-bottom: 20px;");
    layout->addWidget(titleLabel);
    
    // 图片
    QLabel *imageLabel = new QLabel();
    imageLabel->setPixmap(QPixmap(":/images/step2.png").scaled(400, 300, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(imageLabel);
    
    // 按钮
    completeBtn2 = new QPushButton("已完成");
    completeBtn2->setFixedSize(150, 40);
    connect(completeBtn2, &QPushButton::clicked, this, &MainWindow::goToStep3);
    
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(completeBtn2);
    btnLayout->addStretch();
    
    layout->addLayout(btnLayout);
    layout->addStretch();
    
    return widget;
}

// 创建步骤3页面 - 旋压止血
QWidget *MainWindow::createStep3Widget()
{
    QWidget *widget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(widget);
    
    // 标题
    QLabel *titleLabel = new QLabel("旋压止血");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; margin-bottom: 20px;");
    layout->addWidget(titleLabel);
    
    // 图片
    QLabel *imageLabel = new QLabel();
    imageLabel->setPixmap(QPixmap(":/images/step3.png").scaled(400, 300, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(imageLabel);
    
    // 压力输入
    QHBoxLayout *inputLayout = new QHBoxLayout();
    QLabel *inputLabel = new QLabel("压力值:");
    pressureInput3 = new QSpinBox();
    pressureInput3->setRange(0, 1400);
    pressureInput3->setSingleStep(50);
    pressureInput3->setValue(0);
    pressureInput3->setFixedWidth(100);
    connect(pressureInput3, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep3Input);
    
    inputLayout->addStretch();
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput3);
    inputLayout->addStretch();
    
    layout->addLayout(inputLayout);
    
    // 进度条
    progressBar3 = new QProgressBar();
    progressBar3->setRange(0, 1400);
    progressBar3->setValue(0);
    progressBar3->setTextVisible(true);
    progressBar3->setFormat("%v / 1400");
    progressBar3->setFixedWidth(400);
    
    QHBoxLayout *progressLayout = new QHBoxLayout();
    progressLayout->addStretch();
    progressLayout->addWidget(progressBar3);
    progressLayout->addStretch();
    
    layout->addLayout(progressLayout);
    layout->addStretch();
    
    return widget;
}

// 创建步骤4页面 - 自动气压止血
QWidget *MainWindow::createStep4Widget()
{
    QWidget *widget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(widget);
    
    // 标题
    QLabel *titleLabel = new QLabel("自动气压止血");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; margin-bottom: 20px;");
    layout->addWidget(titleLabel);
    
    // 图片
    QLabel *imageLabel = new QLabel();
    imageLabel->setPixmap(QPixmap(":/images/step4.png").scaled(400, 300, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(imageLabel);
    
    // 压力输入
    QHBoxLayout *inputLayout = new QHBoxLayout();
    QLabel *inputLabel = new QLabel("压力值:");
    pressureInput4 = new QSpinBox();
    pressureInput4->setRange(1400, 1900);
    pressureInput4->setSingleStep(50);
    pressureInput4->setValue(1400);
    pressureInput4->setFixedWidth(100);
    connect(pressureInput4, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep4Input);
    
    inputLayout->addStretch();
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput4);
    inputLayout->addStretch();
    
    layout->addLayout(inputLayout);
    
    // 进度条
    progressBar4 = new QProgressBar();
    progressBar4->setRange(1400, 1900);
    progressBar4->setValue(1400);
    progressBar4->setTextVisible(true);
    progressBar4->setFormat("%v / 1900");
    progressBar4->setFixedWidth(400);
    
    QHBoxLayout *progressLayout = new QHBoxLayout();
    progressLayout->addStretch();
    progressLayout->addWidget(progressBar4);
    progressLayout->addStretch();
    
    layout->addLayout(progressLayout);
    layout->addStretch();
    
    return widget;
}

// 创建步骤5页面 - 监测压力
QWidget *MainWindow::createStep5Widget()
{
    QWidget *widget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(widget);
    
    // 标题
    QLabel *titleLabel = new QLabel("监测血压");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; margin-bottom: 20px;");
    layout->addWidget(titleLabel);
    
    // 图片
    QLabel *imageLabel = new QLabel();
    imageLabel->setPixmap(QPixmap(":/images/step5.png").scaled(400, 200, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(imageLabel);
    
    // 压力输入
    QHBoxLayout *inputLayout = new QHBoxLayout();
    QLabel *inputLabel = new QLabel("压力值:");
    pressureInput5 = new QSpinBox();
    pressureInput5->setRange(0, 2000);
    pressureInput5->setSingleStep(50);
    pressureInput5->setValue(1900);
    pressureInput5->setFixedWidth(100);
    connect(pressureInput5, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep5Input);
    
    inputLayout->addStretch();
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput5);
    inputLayout->addStretch();
    
    layout->addLayout(inputLayout);
    
    // 图表
    series = new QLineSeries();
    chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("压力监测图");
    
    axisX = new QValueAxis();
    axisX->setTitleText("时间点");
    axisX->setRange(0, 10);
    axisX->setTickCount(11);
    
    axisY = new QValueAxis();
    axisY->setTitleText("压力值");
    axisY->setRange(0, 2000);
    
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisX);
    series->attachAxis(axisY);
    
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setMinimumHeight(250);
    
    layout->addWidget(chartView);
    
    return widget;
}

// 页面转换：步骤1 -> 步骤2
void MainWindow::goToStep2()
{
    stackedWidget->setCurrentIndex(1);
}

// 页面转换：步骤2 -> 步骤3
void MainWindow::goToStep3()
{
    // 重置步骤3的值
    pressureInput3->setValue(0);
    progressBar3->setValue(0);
    stackedWidget->setCurrentIndex(2);
}

// 处理步骤3的输入值
void MainWindow::handleStep3Input(int value)
{
    progressBar3->setValue(value);
    
    // 当值达到1400时，自动进入下一步
    if (value >= 1400) {
        QTimer::singleShot(500, [this]() {
            stackedWidget->setCurrentIndex(3);
        });
    }
}

// 处理步骤4的输入值
void MainWindow::handleStep4Input(int value)
{
    progressBar4->setValue(value);
    
    // 当值达到1900时，自动进入下一步
    if (value >= 1900) {
        QTimer::singleShot(500, [this]() {
            // 设置初始值
            initialValue = 1900;
            
            // 重置图表数据
            series->clear();
            pressureData.clear();
            dataPointCounter = 0;
            
            // 添加初始点
            series->append(dataPointCounter, initialValue);
            pressureData.append(QPointF(dataPointCounter, initialValue));
            dataPointCounter++;
            
            stackedWidget->setCurrentIndex(4);
        });
    }
}

// 处理步骤5的输入值
void MainWindow::handleStep5Input(int value)
{
    // 添加数据点到图表
    series->append(dataPointCounter, value);
    pressureData.append(QPointF(dataPointCounter, value));
    dataPointCounter++;
    
    // 如果数据点超过10个，调整X轴范围
    if (dataPointCounter > 10) {
        axisX->setRange(dataPointCounter - 10, dataPointCounter);
    }
    
    // 检查是否低于初始值的50%
    if (initialValue > 0 && value <= initialValue * 0.5) {
        showAlert();
    }
}

// 显示警告对话框
void MainWindow::showAlert()
{
    QMessageBox alertBox;
    alertBox.setIcon(QMessageBox::Warning);
    alertBox.setWindowTitle("警告");
    alertBox.setText("压力已下降到初始值的50%！");
    alertBox.setInformativeText("请检查止血效果！");
    alertBox.setStandardButtons(QMessageBox::Ok);
    alertBox.exec();
}
