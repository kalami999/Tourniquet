#include "mainwindow.h"
#include <QFile>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QGraphicsDropShadowEffect>
#include <QScreen>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), initialValue(0), dataPointCounter(0)
{
    // 设置窗口标题和全屏显示
    setWindowTitle("止血带操作引导程序");
    showFullScreen(); // 改为全屏显示
    
    // 获取屏幕尺寸
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int screenWidth = screenGeometry.width();
    int screenHeight = screenGeometry.height();
    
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
    
    // 添加ESC键退出全屏的快捷键
    QAction *exitFullScreenAction = new QAction(this);
    exitFullScreenAction->setShortcut(Qt::Key_Escape);
    connect(exitFullScreenAction, &QAction::triggered, this, &MainWindow::toggleFullScreen);
    addAction(exitFullScreenAction);
}

MainWindow::~MainWindow()
{
}

// 新增：切换全屏/窗口模式
void MainWindow::toggleFullScreen()
{
    if (isFullScreen()) {
        showNormal();
        resize(900, 700);
    } else {
        showFullScreen();
    }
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
    
    // 图片容器（添加边框和阴影）- 优化图片占比
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step1.png");
    // 获取当前屏幕尺寸的40%作为图片高度
    int imgHeight = QGuiApplication::primaryScreen()->geometry().height() * 0.4;
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumHeight(imgHeight);
    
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
    
    // 图片容器 - 优化图片占比
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step2.png");
    // 获取当前屏幕尺寸的40%作为图片高度
    int imgHeight = QGuiApplication::primaryScreen()->geometry().height() * 0.4;
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumHeight(imgHeight);
    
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
    
    // 图片容器 - 优化图片占比
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step3.png");
    // 获取当前屏幕尺寸的35%作为图片高度
    int imgHeight = QGuiApplication::primaryScreen()->geometry().height() * 0.35;
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumHeight(imgHeight);
    
    imageLayout->addWidget(imageLabel);
    layout->addWidget(imageFrame);
    
    // 说明文本
    QLabel *descLabel = new QLabel("旋转止血带上的旋钮，增加压力至止血效果。目标压力值：1000");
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
    pressureInput3->setRange(0, 1000);
    pressureInput3->setSingleStep(50);
    pressureInput3->setValue(0);
    pressureInput3->setFixedWidth(150);
    pressureInput3->setFixedHeight(45);
    pressureInput3->setAlignment(Qt::AlignCenter);
    pressureInput3->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    pressureInput3->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");
    pressureInput3->setSuffix(" mmHg");
    pressureInput3->setToolTip("请输入当前压力值 (0-1000 mmHg)");
    
    // 实时更新进度条
    connect(pressureInput3, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep3Input);
    
    // 增加一个滑块以方便调整值
    QSlider *slider3 = new QSlider(Qt::Horizontal);
    slider3->setRange(0, 1000);
    slider3->setSingleStep(50);
    slider3->setPageStep(100);
    slider3->setValue(0);
    slider3->setFixedWidth(400);
    slider3->setFixedHeight(30);
    slider3->setStyleSheet("QSlider::groove:horizontal { height: 8px; background: #ecf0f1; border-radius: 4px; }"
                          "QSlider::handle:horizontal { background: #3498db; border-radius: 8px; width: 16px; margin: -4px 0; }");
    
    // 连接滑块和输入框
    connect(slider3, &QSlider::valueChanged, pressureInput3, &QSpinBox::setValue);
    connect(pressureInput3, QOverload<int>::of(&QSpinBox::valueChanged), slider3, &QSlider::setValue);
    
    inputLayout->addStretch();
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput3);
    inputLayout->addStretch();
    
    controlLayout->addLayout(inputLayout);
    controlLayout->addWidget(slider3, 0, Qt::AlignCenter);
    
    // 进度条
    QVBoxLayout *progressLayout = new QVBoxLayout();
    QLabel *progressLabel = new QLabel("压力进度:");
    progressLabel->setAlignment(Qt::AlignLeft);
    progressLabel->setObjectName("inputLabel");
    progressLayout->addWidget(progressLabel);
    
    progressBar3 = new QProgressBar();
    progressBar3->setRange(0, 1000);
    progressBar3->setValue(0);
    progressBar3->setTextVisible(true);
    progressBar3->setFormat("%v / 1000 mmHg");
    // 增大进度条尺寸
    progressBar3->setFixedWidth(600);
    progressBar3->setFixedHeight(60);
    
    progressLayout->addWidget(progressBar3);
    
    // 添加进度说明
    QHBoxLayout *progressInfoLayout = new QHBoxLayout();
    QLabel *minLabel = new QLabel("0");
    minLabel->setStyleSheet("color: #7f8c8d; font-size: 16px;");
    QLabel *maxLabel = new QLabel("1000");
    maxLabel->setStyleSheet("color: #2ecc71; font-weight: bold; font-size: 16px;");
    progressInfoLayout->addWidget(minLabel);
    progressInfoLayout->addStretch();
    progressInfoLayout->addWidget(maxLabel);
    progressLayout->addLayout(progressInfoLayout);
    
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
    
    // 图片容器 - 优化图片占比
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step4.png");
    // 获取当前屏幕尺寸的35%作为图片高度
    int imgHeight = QGuiApplication::primaryScreen()->geometry().height() * 0.35;
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumHeight(imgHeight);
    
    imageLayout->addWidget(imageLabel);
    layout->addWidget(imageFrame);
    
    // 说明文本
    QLabel *descLabel = new QLabel("启动自动气压系统，增加压力至2000，确保完全止血。");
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
    pressureInput4->setRange(1000, 2000);
    pressureInput4->setSingleStep(50);
    pressureInput4->setValue(1000);
    pressureInput4->setFixedWidth(150);
    pressureInput4->setFixedHeight(45);
    pressureInput4->setAlignment(Qt::AlignCenter);
    pressureInput4->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    pressureInput4->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");
    pressureInput4->setSuffix(" mmHg");
    pressureInput4->setToolTip("请输入当前压力值 (1000-2000 mmHg)");
    
    // 实时更新进度条
    connect(pressureInput4, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep4Input);
    
    // 增加一个滑块以方便调整值
    QSlider *slider4 = new QSlider(Qt::Horizontal);
    slider4->setRange(1000, 2000);
    slider4->setSingleStep(50);
    slider4->setPageStep(100);
    slider4->setValue(1000);
    slider4->setFixedWidth(400);
    slider4->setFixedHeight(30);
    slider4->setStyleSheet("QSlider::groove:horizontal { height: 8px; background: #ecf0f1; border-radius: 4px; }"
                          "QSlider::handle:horizontal { background: #3498db; border-radius: 8px; width: 16px; margin: -4px 0; }");
    
    // 连接滑块和输入框
    connect(slider4, &QSlider::valueChanged, pressureInput4, &QSpinBox::setValue);
    connect(pressureInput4, QOverload<int>::of(&QSpinBox::valueChanged), slider4, &QSlider::setValue);
    
    inputLayout->addStretch();
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput4);
    inputLayout->addStretch();
    
    controlLayout->addLayout(inputLayout);
    controlLayout->addWidget(slider4, 0, Qt::AlignCenter);
    
    // 进度条
    QVBoxLayout *progressLayout = new QVBoxLayout();
    QLabel *progressLabel = new QLabel("压力进度:");
    progressLabel->setAlignment(Qt::AlignLeft);
    progressLabel->setObjectName("inputLabel");
    progressLayout->addWidget(progressLabel);
    
    progressBar4 = new QProgressBar();
    progressBar4->setRange(1000, 2000);
    progressBar4->setValue(1000);
    progressBar4->setTextVisible(true);
    progressBar4->setFormat("%v / 2000 mmHg");
    // 增大进度条尺寸
    progressBar4->setFixedWidth(600);
    progressBar4->setFixedHeight(60);
    
    progressLayout->addWidget(progressBar4);
    
    // 添加进度说明
    QHBoxLayout *progressInfoLayout = new QHBoxLayout();
    QLabel *minLabel = new QLabel("1000");
    minLabel->setStyleSheet("color: #f39c12; font-size: 16px;");
    QLabel *maxLabel = new QLabel("2000");
    maxLabel->setStyleSheet("color: #2ecc71; font-weight: bold; font-size: 16px;");
    progressInfoLayout->addWidget(minLabel);
    progressInfoLayout->addStretch();
    progressInfoLayout->addWidget(maxLabel);
    progressLayout->addLayout(progressInfoLayout);
    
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
    
    // 图片和控制面板水平布局 - 优化布局
    QHBoxLayout *contentLayout = new QHBoxLayout();
    
    // 左侧图片 - 确保完整显示
    QFrame *imageFrame = new QFrame();
    imageFrame->setFrameShape(QFrame::StyledPanel);
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    QLabel *imageLabel = new QLabel();
    QPixmap pixmap(":/images/step5.png");
    
    // 获取图片原始尺寸，保持宽高比并确保完全显示
    int imgWidth = pixmap.width();
    int imgHeight = pixmap.height();
    double aspectRatio = (double)imgWidth / imgHeight;
    
    // 设置图片高度为屏幕高度的35%，宽度相应调整以保持宽高比
    int displayHeight = QGuiApplication::primaryScreen()->geometry().height() * 0.35;
    int displayWidth = displayHeight * aspectRatio;
    
    // 设置图片并保持宽高比
    imageLabel->setPixmap(pixmap.scaled(displayWidth, displayHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumSize(displayWidth, displayHeight);
    imageLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    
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
    pressureInput5->setFixedWidth(150);
    pressureInput5->setFixedHeight(45);
    pressureInput5->setAlignment(Qt::AlignCenter);
    pressureInput5->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    pressureInput5->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");
    pressureInput5->setSuffix(" mmHg");
    pressureInput5->setToolTip("请输入当前压力值 (0-2000 mmHg)");
    
    // 实时更新图表
    connect(pressureInput5, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep5Input);
    
    // 增加一个滑块以方便调整值
    QSlider *slider5 = new QSlider(Qt::Horizontal);
    slider5->setRange(0, 2000);
    slider5->setSingleStep(50);
    slider5->setPageStep(100);
    slider5->setValue(1900);
    slider5->setFixedWidth(300);
    slider5->setFixedHeight(30);
    slider5->setStyleSheet("QSlider::groove:horizontal { height: 8px; background: #ecf0f1; border-radius: 4px; }"
                          "QSlider::handle:horizontal { background: #3498db; border-radius: 8px; width: 16px; margin: -4px 0; }");
    
    // 连接滑块和输入框
    connect(slider5, &QSlider::valueChanged, pressureInput5, &QSpinBox::setValue);
    connect(pressureInput5, QOverload<int>::of(&QSpinBox::valueChanged), slider5, &QSlider::setValue);
    
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(pressureInput5);
    
    controlLayout->addLayout(inputLayout);
    controlLayout->addWidget(slider5, 0, Qt::AlignCenter);
    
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
    warningLine->append(0, 1000);
    warningLine->append(10, 1000);
    chart->addSeries(warningLine);
    warningLine->attachAxis(axisX);
    warningLine->attachAxis(axisY);
    
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    // 适应全屏模式，增加图表高度
    chartView->setMinimumHeight(QGuiApplication::primaryScreen()->geometry().height() * 0.35);
    
    chartLayout->addWidget(chartView);
    layout->addWidget(chartFrame);
    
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
    
    // 增强进度条颜色变化效果
    int percent = (value * 100) / 1000;
    QString styleSheet;
    
    if (percent < 30) {
        styleSheet = "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; text-align: center; background-color: #ecf0f1; color: #34495e; font-size: 18px; font-weight: bold; height: 60px; }"
                     "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f1c40f, stop:1 #f39c12); border-radius: 6px; margin: 1px; }";
    } else if (percent < 70) {
        styleSheet = "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; text-align: center; background-color: #ecf0f1; color: #34495e; font-size: 18px; font-weight: bold; height: 60px; }"
                     "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f39c12, stop:1 #e67e22); border-radius: 6px; margin: 1px; }";
    } else {
        styleSheet = "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; text-align: center; background-color: #ecf0f1; color: #34495e; font-size: 18px; font-weight: bold; height: 60px; }"
                     "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #e67e22, stop:1 #2ecc71); border-radius: 6px; margin: 1px; }";
    }
    
    progressBar3->setStyleSheet(styleSheet);
    
    // 当值达到1000时，自动进入下一步
    if (value >= 1000) {
        QTimer::singleShot(500, [this]() {
            stackedWidget->setCurrentIndex(3);
        });
    }
}

// 处理步骤4的输入值
void MainWindow::handleStep4Input(int value)
{
    progressBar4->setValue(value);
    
    // 增强进度条颜色变化效果
    int percent = ((value - 1000) * 100) / 1000;
    QString styleSheet;
    
    if (percent < 30) {
        styleSheet = "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; text-align: center; background-color: #ecf0f1; color: #34495e; font-size: 18px; font-weight: bold; height: 60px; }"
                     "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f1c40f, stop:1 #f39c12); border-radius: 6px; margin: 1px; }";
    } else if (percent < 70) {
        styleSheet = "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; text-align: center; background-color: #ecf0f1; color: #34495e; font-size: 18px; font-weight: bold; height: 60px; }"
                     "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f39c12, stop:1 #e67e22); border-radius: 6px; margin: 1px; }";
    } else {
        styleSheet = "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; text-align: center; background-color: #ecf0f1; color: #34495e; font-size: 18px; font-weight: bold; height: 60px; }"
                     "QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #e67e22, stop:1 #2ecc71); border-radius: 6px; margin: 1px; }";
    }
    
    progressBar4->setStyleSheet(styleSheet);
    
    // 当值达到2000时，自动进入下一步
    if (value >= 2000) {
        QTimer::singleShot(500, [this]() {
            // 设置初始值
            initialValue = 2000;
            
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
