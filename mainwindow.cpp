#include "mainwindow.h"
#include <QFile>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QGraphicsDropShadowEffect>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), initialValue(0), dataPointCounter(0)
{
    // 设置窗口标题和大小
    setWindowTitle("止血带操作引导程序");
    resize(900, 700);
    setMinimumSize(800, 600);
    
    // 加载样式表
    QFile styleFile(":/style.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(styleFile.readAll());
        setStyleSheet(styleSheet);
        styleFile.close();
    }
    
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
    
    // 为窗口添加阴影效果
    QGraphicsDropShadowEffect *windowShadow = new QGraphicsDropShadowEffect(this);
    windowShadow->setBlurRadius(20);
    windowShadow->setColor(QColor(0, 0, 0, 80));
    windowShadow->setOffset(0, 0);
    setGraphicsEffect(windowShadow);
}

MainWindow::~MainWindow()
{
}

// 创建步骤1页面 - 展开止血带
QWidget *MainWindow::createStep1Widget()
{
    QWidget *widget = new QWidget();
    widget->setObjectName("stepContainer");
    QVBoxLayout *layout = new QVBoxLayout(widget);
    layout->setSpacing(20);
    layout->setContentsMargins(30, 30, 30, 30);
    
    // 步骤指示器
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    QFrame *stepIndicator = new QFrame();
    stepIndicator->setObjectName("stepIndicator");
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    for (int i = 1; i <= 5; i++) {
        QLabel *stepNumber = new QLabel(QString::number(i));
        stepNumber->setObjectName("stepNumber");
        if (i == 1) stepNumber->setObjectName("stepNumber stepActive");
        indicatorLayout->addWidget(stepNumber);
        
        // 添加连接线（除了最后一个步骤）
        if (i < 5) {
            QFrame *line = new QFrame();
            line->setFrameShape(QFrame::HLine);
            line->setFrameShadow(QFrame::Sunken);
            line->setFixedWidth(50);
            indicatorLayout->addWidget(line);
        }
    }
    
    stepIndicatorLayout->addStretch();
    stepIndicatorLayout->addWidget(stepIndicator);
    stepIndicatorLayout->addStretch();
    layout->addLayout(stepIndicatorLayout);
    
    // 标题
    QLabel *titleLabel = new QLabel("展开止血带");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);
    
    // 图片容器（添加边框和阴影）
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px;");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step1.png");
    imageLabel->setPixmap(pixmap.scaled(500, 350, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    
    // 为图片添加阴影效果
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 0);
    imageLabel->setGraphicsEffect(shadow);
    
    imageLayout->addWidget(imageLabel);
    layout->addWidget(imageFrame);
    
    // 说明文本
    QLabel *descLabel = new QLabel("请将止血带完全展开，确保没有扭曲或打结。");
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    layout->addWidget(descLabel);
    
    // 按钮
    completeBtn1 = new QPushButton("已完成，进入下一步");
    completeBtn1->setIcon(QIcon(":/images/next.png"));
    completeBtn1->setIconSize(QSize(20, 20));
    completeBtn1->setFixedSize(220, 50);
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
    widget->setObjectName("stepContainer");
    QVBoxLayout *layout = new QVBoxLayout(widget);
    layout->setSpacing(20);
    layout->setContentsMargins(30, 30, 30, 30);
    
    // 步骤指示器
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    QFrame *stepIndicator = new QFrame();
    stepIndicator->setObjectName("stepIndicator");
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    for (int i = 1; i <= 5; i++) {
        QLabel *stepNumber = new QLabel(QString::number(i));
        stepNumber->setObjectName("stepNumber");
        if (i == 2) stepNumber->setObjectName("stepNumber stepActive");
        indicatorLayout->addWidget(stepNumber);
        
        // 添加连接线（除了最后一个步骤）
        if (i < 5) {
            QFrame *line = new QFrame();
            line->setFrameShape(QFrame::HLine);
            line->setFrameShadow(QFrame::Sunken);
            line->setFixedWidth(50);
            indicatorLayout->addWidget(line);
        }
    }
    
    stepIndicatorLayout->addStretch();
    stepIndicatorLayout->addWidget(stepIndicator);
    stepIndicatorLayout->addStretch();
    layout->addLayout(stepIndicatorLayout);
    
    // 标题
    QLabel *titleLabel = new QLabel("固定止血带");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);
    
    // 图片容器
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px;");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step2.png");
    imageLabel->setPixmap(pixmap.scaled(500, 350, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    
    // 为图片添加阴影效果
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 0);
    imageLabel->setGraphicsEffect(shadow);
    
    imageLayout->addWidget(imageLabel);
    layout->addWidget(imageFrame);
    
    // 说明文本
    QLabel *descLabel = new QLabel("将止血带固定在肢体近端，距离伤口5-7厘米处。");
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    layout->addWidget(descLabel);
    
    // 按钮
    completeBtn2 = new QPushButton("已完成，进入下一步");
    completeBtn2->setIcon(QIcon(":/images/next.png"));
    completeBtn2->setIconSize(QSize(20, 20));
    completeBtn2->setFixedSize(220, 50);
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
    widget->setObjectName("stepContainer");
    QVBoxLayout *layout = new QVBoxLayout(widget);
    layout->setSpacing(20);
    layout->setContentsMargins(30, 30, 30, 30);
    
    // 步骤指示器
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    QFrame *stepIndicator = new QFrame();
    stepIndicator->setObjectName("stepIndicator");
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    for (int i = 1; i <= 5; i++) {
        QLabel *stepNumber = new QLabel(QString::number(i));
        stepNumber->setObjectName("stepNumber");
        if (i == 3) stepNumber->setObjectName("stepNumber stepActive");
        indicatorLayout->addWidget(stepNumber);
        
        // 添加连接线（除了最后一个步骤）
        if (i < 5) {
            QFrame *line = new QFrame();
            line->setFrameShape(QFrame::HLine);
            line->setFrameShadow(QFrame::Sunken);
            line->setFixedWidth(50);
            indicatorLayout->addWidget(line);
        }
    }
    
    stepIndicatorLayout->addStretch();
    stepIndicatorLayout->addWidget(stepIndicator);
    stepIndicatorLayout->addStretch();
    layout->addLayout(stepIndicatorLayout);
    
    // 标题
    QLabel *titleLabel = new QLabel("旋压止血");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);
    
    // 图片容器
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px;");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step3.png");
    imageLabel->setPixmap(pixmap.scaled(500, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    
    // 为图片添加阴影效果
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 0);
    imageLabel->setGraphicsEffect(shadow);
    
    imageLayout->addWidget(imageLabel);
    layout->addWidget(imageFrame);
    
    // 说明文本
    QLabel *descLabel = new QLabel("旋转止血带上的旋钮，增加压力至止血效果。目标压力值：1400");
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    layout->addWidget(descLabel);
    
    // 输入控制面板
    QFrame *controlPanel = new QFrame();
    controlPanel->setStyleSheet("background-color: #f9f9f9; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    
    // 压力输入
    QHBoxLayout *inputLayout = new QHBoxLayout();
    QLabel *inputLabel = new QLabel("当前压力值:");
    inputLabel->setObjectName("inputLabel");
    pressureInput3 = new QSpinBox();
    pressureInput3->setRange(0, 1400);  // 确保只能输入正整数
    pressureInput3->setSingleStep(50);
    pressureInput3->setValue(0);
    pressureInput3->setFixedWidth(150);  // 增加宽度
    pressureInput3->setFixedHeight(45);  // 增加高度
    pressureInput3->setAlignment(Qt::AlignCenter);
    pressureInput3->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    pressureInput3->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");  // 确保文字为黑色且更大
    
    // 添加前缀或后缀使单位更明确
    pressureInput3->setSuffix(" mmHg");
    
    // 添加工具提示
    pressureInput3->setToolTip("请输入当前压力值 (0-1400 mmHg)");
    
    connect(pressureInput3, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep3Input);
    
    inputLayout->addStretch();
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput3);
    inputLayout->addStretch();
    
    controlLayout->addLayout(inputLayout);
    
    // 进度条
    QVBoxLayout *progressLayout = new QVBoxLayout();
    QLabel *progressLabel = new QLabel("压力进度:");
    progressLabel->setAlignment(Qt::AlignLeft);
    progressLabel->setObjectName("inputLabel");
    progressLayout->addWidget(progressLabel);
    
    progressBar3 = new QProgressBar();
    progressBar3->setRange(0, 1400);
    progressBar3->setValue(0);
    progressBar3->setTextVisible(true);
    progressBar3->setFormat("%v / 1400");
    progressBar3->setFixedWidth(500);
    progressBar3->setFixedHeight(30);
    
    progressLayout->addWidget(progressBar3);
    
    controlLayout->addLayout(progressLayout);
    layout->addWidget(controlPanel);
    
    layout->addStretch();
    
    return widget;
}

// 创建步骤4页面 - 自动气压止血
QWidget *MainWindow::createStep4Widget()
{
    QWidget *widget = new QWidget();
    widget->setObjectName("stepContainer");
    QVBoxLayout *layout = new QVBoxLayout(widget);
    layout->setSpacing(20);
    layout->setContentsMargins(30, 30, 30, 30);
    
    // 步骤指示器
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    QFrame *stepIndicator = new QFrame();
    stepIndicator->setObjectName("stepIndicator");
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    for (int i = 1; i <= 5; i++) {
        QLabel *stepNumber = new QLabel(QString::number(i));
        stepNumber->setObjectName("stepNumber");
        if (i == 4) stepNumber->setObjectName("stepNumber stepActive");
        indicatorLayout->addWidget(stepNumber);
        
        // 添加连接线（除了最后一个步骤）
        if (i < 5) {
            QFrame *line = new QFrame();
            line->setFrameShape(QFrame::HLine);
            line->setFrameShadow(QFrame::Sunken);
            line->setFixedWidth(50);
            indicatorLayout->addWidget(line);
        }
    }
    
    stepIndicatorLayout->addStretch();
    stepIndicatorLayout->addWidget(stepIndicator);
    stepIndicatorLayout->addStretch();
    layout->addLayout(stepIndicatorLayout);
    
    // 标题
    QLabel *titleLabel = new QLabel("自动气压止血");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);
    
    // 图片容器
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px;");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step4.png");
    imageLabel->setPixmap(pixmap.scaled(500, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    
    // 为图片添加阴影效果
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 0);
    imageLabel->setGraphicsEffect(shadow);
    
    imageLayout->addWidget(imageLabel);
    layout->addWidget(imageFrame);
    
    // 说明文本
    QLabel *descLabel = new QLabel("启动自动气压系统，增加压力至1900，确保完全止血。");
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    layout->addWidget(descLabel);
    
    // 输入控制面板
    QFrame *controlPanel = new QFrame();
    controlPanel->setStyleSheet("background-color: #f9f9f9; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    
    // 压力输入
    QHBoxLayout *inputLayout = new QHBoxLayout();
    QLabel *inputLabel = new QLabel("当前压力值:");
    inputLabel->setObjectName("inputLabel");
    pressureInput4 = new QSpinBox();
    pressureInput4->setRange(1400, 1900);  // 确保只能输入正整数
    pressureInput4->setSingleStep(50);
    pressureInput4->setValue(1400);
    pressureInput4->setFixedWidth(150);  // 增加宽度
    pressureInput4->setFixedHeight(45);  // 增加高度
    pressureInput4->setAlignment(Qt::AlignCenter);
    pressureInput4->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    pressureInput4->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");  // 确保文字为黑色且更大
    
    // 添加前缀或后缀使单位更明确
    pressureInput4->setSuffix(" mmHg");
    
    // 添加工具提示
    pressureInput4->setToolTip("请输入当前压力值 (1400-1900 mmHg)");
    
    connect(pressureInput4, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep4Input);
    
    inputLayout->addStretch();
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput4);
    inputLayout->addStretch();
    
    controlLayout->addLayout(inputLayout);
    
    // 进度条
    QVBoxLayout *progressLayout = new QVBoxLayout();
    QLabel *progressLabel = new QLabel("压力进度:");
    progressLabel->setAlignment(Qt::AlignLeft);
    progressLabel->setObjectName("inputLabel");
    progressLayout->addWidget(progressLabel);
    
    progressBar4 = new QProgressBar();
    progressBar4->setRange(1400, 1900);
    progressBar4->setValue(1400);
    progressBar4->setTextVisible(true);
    progressBar4->setFormat("%v / 1900");
    progressBar4->setFixedWidth(500);
    progressBar4->setFixedHeight(30);
    
    progressLayout->addWidget(progressBar4);
    
    controlLayout->addLayout(progressLayout);
    layout->addWidget(controlPanel);
    
    layout->addStretch();
    
    return widget;
}

// 创建步骤5页面 - 监测压力
QWidget *MainWindow::createStep5Widget()
{
    QWidget *widget = new QWidget();
    widget->setObjectName("stepContainer");
    QVBoxLayout *layout = new QVBoxLayout(widget);
    layout->setSpacing(20);
    layout->setContentsMargins(30, 30, 30, 30);
    
    // 步骤指示器
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    QFrame *stepIndicator = new QFrame();
    stepIndicator->setObjectName("stepIndicator");
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    for (int i = 1; i <= 5; i++) {
        QLabel *stepNumber = new QLabel(QString::number(i));
        stepNumber->setObjectName("stepNumber");
        if (i == 5) stepNumber->setObjectName("stepNumber stepActive");
        indicatorLayout->addWidget(stepNumber);
        
        // 添加连接线（除了最后一个步骤）
        if (i < 5) {
            QFrame *line = new QFrame();
            line->setFrameShape(QFrame::HLine);
            line->setFrameShadow(QFrame::Sunken);
            line->setFixedWidth(50);
            indicatorLayout->addWidget(line);
        }
    }
    
    stepIndicatorLayout->addStretch();
    stepIndicatorLayout->addWidget(stepIndicator);
    stepIndicatorLayout->addStretch();
    layout->addLayout(stepIndicatorLayout);
    
    // 标题
    QLabel *titleLabel = new QLabel("监测血压");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);
    
    // 图片和控制面板水平布局
    QHBoxLayout *contentLayout = new QHBoxLayout();
    
    // 左侧图片
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px;");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step5.png");
    imageLabel->setPixmap(pixmap.scaled(300, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    
    // 为图片添加阴影效果
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 0);
    imageLabel->setGraphicsEffect(shadow);
    
    imageLayout->addWidget(imageLabel);
    
    // 说明文本
    QLabel *descLabel = new QLabel("请持续监测止血带压力，并观察伤口出血情况。\n当压力低于初始值的50%时，会发出警告。");
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    imageLayout->addWidget(descLabel);
    
    contentLayout->addWidget(imageFrame);
    
    // 右侧控制面板
    QFrame *controlPanel = new QFrame();
    controlPanel->setStyleSheet("background-color: #f9f9f9; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    
    // 压力输入
    QHBoxLayout *inputLayout = new QHBoxLayout();
    QLabel *inputLabel = new QLabel("当前压力值:");
    inputLabel->setObjectName("inputLabel");
    pressureInput5 = new QSpinBox();
    pressureInput5->setRange(0, 2000);
    pressureInput5->setSingleStep(50);
    pressureInput5->setValue(1900);
    pressureInput5->setFixedWidth(120);
    pressureInput5->setFixedHeight(35);
    pressureInput5->setAlignment(Qt::AlignCenter);
    connect(pressureInput5, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep5Input);
    
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput5);
    
    controlLayout->addLayout(inputLayout);
    
    // 警告标签
    QLabel *warningLabel = new QLabel("警告阈值: 950 (初始值的50%)");
    warningLabel->setStyleSheet("color: #e74c3c; font-weight: bold;");
    controlLayout->addWidget(warningLabel);
    
    // 添加一些间距
    controlLayout->addSpacing(15);
    
    contentLayout->addWidget(controlPanel);
    layout->addLayout(contentLayout);
    
    // 图表
    QFrame *chartFrame = new QFrame();
    chartFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    QVBoxLayout *chartLayout = new QVBoxLayout(chartFrame);
    
    QLabel *chartTitle = new QLabel("压力监测图表");
    chartTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50;");
    chartTitle->setAlignment(Qt::AlignCenter);
    chartLayout->addWidget(chartTitle);
    
    series = new QLineSeries();
    series->setName("压力值");
    
    // 设置线条样式
    QPen pen(QColor("#3498db"));
    pen.setWidth(3);
    series->setPen(pen);
    
    chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    
    axisX = new QValueAxis();
    axisX->setTitleText("时间点");
    axisX->setRange(0, 10);
    axisX->setTickCount(11);
    axisX->setLabelFormat("%d");
    
    axisY = new QValueAxis();
    axisY->setTitleText("压力值");
    axisY->setRange(0, 2000);
    axisY->setTickCount(5);
    
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisX);
    series->attachAxis(axisY);
    
    // 警告线
    QLineSeries *warningLine = new QLineSeries();
    warningLine->setName("警告阈值");
    QPen warningPen(QColor("#e74c3c"));
    warningPen.setWidth(2);
    warningPen.setStyle(Qt::DashLine);
    warningLine->setPen(warningPen);
    warningLine->append(0, 950);
    warningLine->append(10, 950);
    chart->addSeries(warningLine);
    warningLine->attachAxis(axisX);
    warningLine->attachAxis(axisY);
    
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setMinimumHeight(300);
    
    chartLayout->addWidget(chartView);
    layout->addWidget(chartFrame);
    
    return widget;
}

// 页面转换：步骤1 -> 步骤2
void MainWindow::goToStep2()
{
    // 创建淡入淡出动画效果
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(this);
    stackedWidget->setGraphicsEffect(effect);
    
    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(300);
    animation->setStartValue(1);
    animation->setEndValue(0);
    animation->setEasingCurve(QEasingCurve::OutCubic);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    
    connect(animation, &QPropertyAnimation::finished, [=]() {
        stackedWidget->setCurrentIndex(1);
        
        QGraphicsOpacityEffect *effect2 = new QGraphicsOpacityEffect(this);
        stackedWidget->setGraphicsEffect(effect2);
        
        QPropertyAnimation *animation2 = new QPropertyAnimation(effect2, "opacity");
        animation2->setDuration(300);
        animation2->setStartValue(0);
        animation2->setEndValue(1);
        animation2->setEasingCurve(QEasingCurve::InCubic);
        animation2->start(QAbstractAnimation::DeleteWhenStopped);
    });
}

// 页面转换：步骤2 -> 步骤3
void MainWindow::goToStep3()
{
    // 创建淡入淡出动画效果
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(this);
    stackedWidget->setGraphicsEffect(effect);
    
    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(300);
    animation->setStartValue(1);
    animation->setEndValue(0);
    animation->setEasingCurve(QEasingCurve::OutCubic);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    
    connect(animation, &QPropertyAnimation::finished, [=]() {
        // 重置步骤3的值
        pressureInput3->setValue(0);
        progressBar3->setValue(0);
        
        stackedWidget->setCurrentIndex(2);
        
        QGraphicsOpacityEffect *effect2 = new QGraphicsOpacityEffect(this);
        stackedWidget->setGraphicsEffect(effect2);
        
        QPropertyAnimation *animation2 = new QPropertyAnimation(effect2, "opacity");
        animation2->setDuration(300);
        animation2->setStartValue(0);
        animation2->setEndValue(1);
        animation2->setEasingCurve(QEasingCurve::InCubic);
        animation2->start(QAbstractAnimation::DeleteWhenStopped);
    });
}

// 处理步骤3的输入值
void MainWindow::handleStep3Input(int value)
{
    progressBar3->setValue(value);
    
    // 设置进度条颜色
    int percent = (value * 100) / 1400;
    QString styleSheet;
    
    if (percent < 30) {
        styleSheet = "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f1c40f, stop:1 #f39c12); }";
    } else if (percent < 70) {
        styleSheet = "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f39c12, stop:1 #e67e22); }";
    } else {
        styleSheet = "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #e67e22, stop:1 #2ecc71); }";
    }
    
    progressBar3->setStyleSheet(styleSheet);
    
    // 当值达到1400时，自动进入下一步
    if (value >= 1400) {
        QTimer::singleShot(500, [this]() {
            // 创建淡入淡出动画效果
            QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(this);
            stackedWidget->setGraphicsEffect(effect);
            
            QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
            animation->setDuration(300);
            animation->setStartValue(1);
            animation->setEndValue(0);
            animation->setEasingCurve(QEasingCurve::OutCubic);
            animation->start(QAbstractAnimation::DeleteWhenStopped);
            
            connect(animation, &QPropertyAnimation::finished, [=]() {
                stackedWidget->setCurrentIndex(3);
                
                QGraphicsOpacityEffect *effect2 = new QGraphicsOpacityEffect(this);
                stackedWidget->setGraphicsEffect(effect2);
                
                QPropertyAnimation *animation2 = new QPropertyAnimation(effect2, "opacity");
                animation2->setDuration(300);
                animation2->setStartValue(0);
                animation2->setEndValue(1);
                animation2->setEasingCurve(QEasingCurve::InCubic);
                animation2->start(QAbstractAnimation::DeleteWhenStopped);
            });
        });
    }
}

// 处理步骤4的输入值
void MainWindow::handleStep4Input(int value)
{
    progressBar4->setValue(value);
    
    // 设置进度条颜色
    int percent = ((value - 1400) * 100) / 500;
    QString styleSheet;
    
    if (percent < 30) {
        styleSheet = "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f1c40f, stop:1 #f39c12); }";
    } else if (percent < 70) {
        styleSheet = "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f39c12, stop:1 #e67e22); }";
    } else {
        styleSheet = "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #e67e22, stop:1 #2ecc71); }";
    }
    
    progressBar4->setStyleSheet(styleSheet);
    
    // 当值达到1900时，自动进入下一步
    if (value >= 1900) {
        QTimer::singleShot(500, [this]() {
            // 创建淡入淡出动画效果
            QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(this);
            stackedWidget->setGraphicsEffect(effect);
            
            QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
            animation->setDuration(300);
            animation->setStartValue(1);
            animation->setEndValue(0);
            animation->setEasingCurve(QEasingCurve::OutCubic);
            animation->start(QAbstractAnimation::DeleteWhenStopped);
            
            connect(animation, &QPropertyAnimation::finished, [=]() {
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
                
                QGraphicsOpacityEffect *effect2 = new QGraphicsOpacityEffect(this);
                stackedWidget->setGraphicsEffect(effect2);
                
                QPropertyAnimation *animation2 = new QPropertyAnimation(effect2, "opacity");
                animation2->setDuration(300);
                animation2->setStartValue(0);
                animation2->setEndValue(1);
                animation2->setEasingCurve(QEasingCurve::InCubic);
                animation2->start(QAbstractAnimation::DeleteWhenStopped);
            });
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
    alertBox.setInformativeText("请立即检查止血效果，必要时重新调整止血带！");
    
    // 自定义警告图标
    QPixmap warningIcon(":/images/warning.png");
    if (!warningIcon.isNull()) {
        alertBox.setIconPixmap(warningIcon.scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    
    // 设置按钮文本
    alertBox.setStandardButtons(QMessageBox::Ok);
    alertBox.button(QMessageBox::Ok)->setText("确认");
    
    alertBox.exec();
}
