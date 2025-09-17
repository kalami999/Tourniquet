/// Includes the header file for the MainWindow class.
#include "mainwindow.h"
/// Includes QFile for file operations, used here for loading stylesheets.
#include <QFile>
/// Includes QPropertyAnimation for creating property animations (though not directly used in current visible code, might be for future enhancements or was part of earlier versions).
#include <QPropertyAnimation>
/// Includes QGraphicsOpacityEffect for applying opacity effects to widgets.
#include <QGraphicsOpacityEffect>
/// Includes QGraphicsDropShadowEffect for applying drop shadow effects to widgets.
#include <QGraphicsDropShadowEffect>
/// Includes QScreen for getting screen information like size.
#include <QScreen>
/// Includes QApplication for accessing application-wide settings and information.
#include <QApplication>

/**
 * @brief Constructor for the MainWindow.
 * Initializes the UI, loads stylesheets, creates step pages, and sets up the window.
 * @param parent The parent widget, default is nullptr.
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),      ///< Calls the QMainWindow constructor.
      initialValue(0),          ///< Initializes initialValue to 0.
      dataPointCounter(0)       ///< Initializes dataPointCounter to 0.
{
    /// Sets the window title.
    // 设置窗口标题 (Original comment: Set window title)
    setWindowTitle("止血带操作引导软件");
    
    /// Loads the stylesheet from the resource file.
    // 加载样式表 (Original comment: Load stylesheet)
    QFile styleFile(":/style.qss"); ///< Creates a QFile object for the stylesheet.
    /// Opens the stylesheet file in read-only mode.
    if (styleFile.open(QFile::ReadOnly)) {
        /// Reads all content from the stylesheet file.
        QString styleSheet = QLatin1String(styleFile.readAll());
        /// Applies the stylesheet to the main window.
        setStyleSheet(styleSheet);
        /// Closes the stylesheet file.
        styleFile.close();
    /// Ends the if block for stylesheet loading.
    }

    /// Creates the QStackedWidget to hold different step pages.
    // 创建堆叠窗口部件 (Original comment: Create stacked widget)
    stackedWidget = new QStackedWidget(this);
    /// Sets the QStackedWidget as the central widget of the main window.
    setCentralWidget(stackedWidget);
    
    /// Creates and adds each step page to the QStackedWidget.
    // 创建并添加各步骤页面 (Original comment: Create and add each step page)
    stackedWidget->addWidget(createStep1Widget()); ///< Adds the widget for step 1.
    stackedWidget->addWidget(createStep2Widget()); ///< Adds the widget for step 2.
    stackedWidget->addWidget(createStep3Widget()); ///< Adds the widget for step 3.
    stackedWidget->addWidget(createStep4Widget()); ///< Adds the widget for step 4.
    stackedWidget->addWidget(createStep5Widget()); ///< Adds the widget for step 5.
    
    /// Sets the currently visible page to the first step (index 0).
    // 显示第一个页面 (Original comment: Display the first page)
    stackedWidget->setCurrentIndex(0);
    
    /// Creates a QAction for toggling window mode with the Escape key.
    // 添加ESC键切换窗口模式的快捷键 (Original comment: Add ESC key shortcut to toggle window mode)
    QAction *toggleWindowModeAction = new QAction(this);
    /// Sets the shortcut for the action to the Escape key.
    toggleWindowModeAction->setShortcut(Qt::Key_Escape);
    /// Connects the action's triggered signal to the toggleFullScreen slot.
    connect(toggleWindowModeAction, &QAction::triggered, this, &MainWindow::toggleFullScreen);
    /// Adds the action to the main window, making the shortcut active.
    addAction(toggleWindowModeAction);
    
    /// Sets the window to be maximized upon showing, instead of full-screen.
    // 设置窗口为最大化显示，而不是全屏 (Original comment: Set window to maximized display, not full-screen)
    showMaximized();
/// Ends the MainWindow constructor.
}

/**
 * @brief Destructor for the MainWindow.
 * Currently empty, but can be used for cleanup if needed.
 */
MainWindow::~MainWindow()
{
/// Ends the MainWindow destructor.
}

/**
 * @brief Toggles the window between full-screen and maximized mode.
 * If the window is currently full-screen, it will be set to maximized.
 * If the window is not full-screen (i.e., maximized or normal), it will be set to full-screen.
 */
// 修改：切换全屏/最大化模式 (Original comment: Modify: toggle full-screen/maximized mode)
void MainWindow::toggleFullScreen()
{
    /// Checks if the window is currently in full-screen mode.
    if (isFullScreen()) {
        /// If full-screen, switch to maximized mode.
        showMaximized(); // 从全屏切换到最大化 (Original comment: Switch from full-screen to maximized)
    /// Else block for when the window is not full-screen.
    } else {
        /// If not full-screen, switch to full-screen mode.
        showFullScreen(); // 从最大化切换到全屏 (Original comment: Switch from maximized to full-screen)
    /// Ends the if-else block.
    }
/// Ends the toggleFullScreen method.
}

/**
 * @brief Creates and returns the widget for Step 1: Unfold Tourniquet.
 * This page includes an image, description, and a button to proceed to the next step.
 * @return A QWidget pointer to the created step 1 page.
 */
// 创建步骤1页面 - 展开止血带 (Original comment: Create step 1 page - Unfold Tourniquet)
QWidget *MainWindow::createStep1Widget()
{
    /// Creates a new QWidget to serve as the container for this step.
    QWidget *widget = new QWidget();
    /// Sets an object name for styling purposes.
    widget->setObjectName("stepContainer");
    /// Creates a QVBoxLayout to arrange elements vertically.
    QVBoxLayout *layout = new QVBoxLayout(widget);
    /// Sets the spacing between widgets in the layout.
    layout->setSpacing(20);
    /// Sets the margins around the layout.
    layout->setContentsMargins(30, 30, 30, 30);
    
    /// Creates a QHBoxLayout for the step indicator.
    // 步骤指示器 (Original comment: Step indicator)
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    /// Creates a QFrame to visually group the step numbers.
    QFrame *stepIndicator = new QFrame();
    /// Sets an object name for styling the step indicator.
    stepIndicator->setObjectName("stepIndicator");
    /// Creates a QHBoxLayout for the step numbers within the indicator frame.
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    /// Loops to create 5 step number labels.
    for (int i = 1; i <= 5; i++) {
        /// Creates a QLabel for the current step number.
        QLabel *stepNumber = new QLabel(QString::number(i));
        /// Sets the object name for styling the step number.
        stepNumber->setObjectName("stepNumber");
        /// If it's the first step, also set it as active.
        if (i == 1) stepNumber->setObjectName("stepNumber stepActive");
        /// Adds the step number label to the indicator layout.
        indicatorLayout->addWidget(stepNumber);
        
        /// Adds a connecting line if it's not the last step.
        // 添加连接线（除了最后一个步骤） (Original comment: Add connecting line (except for the last step))
        if (i < 5) {
            /// Creates a QFrame to act as a horizontal line.
            QFrame *line = new QFrame();
            /// Sets the shape of the frame to a horizontal line.
            line->setFrameShape(QFrame::HLine);
            /// Sets the shadow style of the line.
            line->setFrameShadow(QFrame::Sunken);
            /// Sets a fixed width for the line.
            line->setFixedWidth(50);
            /// Adds the line to the indicator layout.
            indicatorLayout->addWidget(line);
        /// Ends the if block for adding lines.
        }
    /// Ends the for loop for creating step indicators.
    }
    
    /// Adds a stretchable space to the left of the step indicator to center it.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator frame to its layout.
    stepIndicatorLayout->addWidget(stepIndicator);
    /// Adds a stretchable space to the right of the step indicator.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator layout to the main page layout.
    layout->addLayout(stepIndicatorLayout);
    
    /// Creates a QLabel for the title of this step.
    // 标题 (Original comment: Title)
    QLabel *titleLabel = new QLabel("展开止血带");
    /// Sets an object name for styling the title label.
    titleLabel->setObjectName("titleLabel");
    /// Aligns the title label to the center.
    titleLabel->setAlignment(Qt::AlignCenter);
    /// Adds the title label to the layout.
    layout->addWidget(titleLabel);
    
    /// Creates a QFrame to contain the image, with styling for border and shadow.
    // 图片容器（添加边框和阴影）- 调整图片高度 (Original comment: Image container (add border and shadow) - adjust image height)
    QFrame *imageFrame = new QFrame();
    /// Sets the frame shape.
    imageFrame->setFrameShape(QFrame::StyledPanel);
    /// Applies custom stylesheet for background, border, radius, padding, and shadow.
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    /// Creates a QVBoxLayout for the image within its frame.
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    /// Creates a QLabel to display the image for this step.
    QLabel *imageLabel = new QLabel();
    /// Loads the image from resources.
    QPixmap pixmap(":/images/step1.png");
    /// Calculates image height as 30% of the main window's height.
    // 获取当前窗口高度的30%作为图片高度 (Original comment: Get 30% of current window height as image height)
    int imgHeight = height() * 0.3;
    /// Scales the pixmap to the calculated height, maintaining aspect ratio, and applies smooth transformation.
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    /// Aligns the image label to the center.
    imageLabel->setAlignment(Qt::AlignCenter);
    /// Sets a minimum height for the image label.
    imageLabel->setMinimumHeight(imgHeight);
    
    /// Adds the image label to its layout.
    imageLayout->addWidget(imageLabel);
    /// Adds the image frame to the main page layout.
    layout->addWidget(imageFrame);
    
    /// Creates a QLabel for the description text of this step.
    // 说明文本 (Original comment: Description text)
    QLabel *descLabel = new QLabel("请将止血带完全展开，确保没有扭曲或打结。");
    /// Aligns the description label to the center.
    descLabel->setAlignment(Qt::AlignCenter);
    /// Applies custom stylesheet for font size, color, and margin.
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    /// Adds the description label to the layout.
    layout->addWidget(descLabel);
    
    /// Creates a QPushButton to proceed to the next step.
    // 按钮 (Original comment: Button)
    completeBtn1 = new QPushButton("已完成，进入下一步");
    /// Sets an icon for the button from resources.
    completeBtn1->setIcon(QIcon(":/images/next.png"));
    /// Sets the size of the icon.
    completeBtn1->setIconSize(QSize(20, 20));
    /// Sets a fixed size for the button.
    completeBtn1->setFixedSize(220, 50);
    /// Connects the button's clicked signal to the goToStep2 slot.
    connect(completeBtn1, &QPushButton::clicked, this, &MainWindow::goToStep2);
    
    /// Creates a QHBoxLayout to center the button.
    QHBoxLayout *btnLayout = new QHBoxLayout();
    /// Adds a stretchable space to the left of the button.
    btnLayout->addStretch();
    /// Adds the button to its layout.
    btnLayout->addWidget(completeBtn1);
    /// Adds a stretchable space to the right of the button.
    btnLayout->addStretch();
    
    /// Adds the button layout to the main page layout.
    layout->addLayout(btnLayout);
    /// Adds a stretchable space at the bottom of the page layout.
    layout->addStretch();
    
    /// Returns the created widget for this step.
    return widget;
/// Ends the createStep1Widget method.
}

/**
 * @brief Creates and returns the widget for Step 2: Secure Tourniquet.
 * This page includes an image, description, and a button to proceed to the next step.
 * @return A QWidget pointer to the created step 2 page.
 */
// 创建步骤2页面 - 固定止血带 (Original comment: Create step 2 page - Secure Tourniquet)
QWidget *MainWindow::createStep2Widget()
{
    /// Creates a new QWidget to serve as the container for this step.
    QWidget *widget = new QWidget();
    /// Sets an object name for styling purposes.
    widget->setObjectName("stepContainer");
    /// Creates a QVBoxLayout to arrange elements vertically.
    QVBoxLayout *layout = new QVBoxLayout(widget);
    /// Sets the spacing between widgets in the layout.
    layout->setSpacing(20);
    /// Sets the margins around the layout.
    layout->setContentsMargins(30, 30, 30, 30);
    
    /// Creates a QHBoxLayout for the step indicator.
    // 步骤指示器 (Original comment: Step indicator)
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    /// Creates a QFrame to visually group the step numbers.
    QFrame *stepIndicator = new QFrame();
    /// Sets an object name for styling the step indicator.
    stepIndicator->setObjectName("stepIndicator");
    /// Creates a QHBoxLayout for the step numbers within the indicator frame.
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    /// Loops to create 5 step number labels.
    for (int i = 1; i <= 5; i++) {
        /// Creates a QLabel for the current step number.
        QLabel *stepNumber = new QLabel(QString::number(i));
        /// Sets the object name for styling the step number.
        stepNumber->setObjectName("stepNumber");
        /// If it's the second step, also set it as active.
        if (i == 2) stepNumber->setObjectName("stepNumber stepActive");
        /// Adds the step number label to the indicator layout.
        indicatorLayout->addWidget(stepNumber);
        
        /// Adds a connecting line if it's not the last step.
        // 添加连接线（除了最后一个步骤） (Original comment: Add connecting line (except for the last step))
        if (i < 5) {
            /// Creates a QFrame to act as a horizontal line.
            QFrame *line = new QFrame();
            /// Sets the shape of the frame to a horizontal line.
            line->setFrameShape(QFrame::HLine);
            /// Sets the shadow style of the line.
            line->setFrameShadow(QFrame::Sunken);
            /// Sets a fixed width for the line.
            line->setFixedWidth(50);
            /// Adds the line to the indicator layout.
            indicatorLayout->addWidget(line);
        /// Ends the if block for adding lines.
        }
    /// Ends the for loop for creating step indicators.
    }
    
    /// Adds a stretchable space to the left of the step indicator to center it.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator frame to its layout.
    stepIndicatorLayout->addWidget(stepIndicator);
    /// Adds a stretchable space to the right of the step indicator.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator layout to the main page layout.
    layout->addLayout(stepIndicatorLayout);
    
    /// Creates a QLabel for the title of this step.
    // 标题 (Original comment: Title)
    QLabel *titleLabel = new QLabel("固定止血带");
    /// Sets an object name for styling the title label.
    titleLabel->setObjectName("titleLabel");
    /// Aligns the title label to the center.
    titleLabel->setAlignment(Qt::AlignCenter);
    /// Adds the title label to the layout.
    layout->addWidget(titleLabel);
    
    /// Creates a QFrame to contain the image, with styling for border and shadow.
    // 图片容器 - 调整图片高度 (Original comment: Image container - adjust image height)
    QFrame *imageFrame = new QFrame();
    /// Sets the frame shape.
    imageFrame->setFrameShape(QFrame::StyledPanel);
    /// Applies custom stylesheet for background, border, radius, padding, and shadow.
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    /// Creates a QVBoxLayout for the image within its frame.
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    /// Creates a QLabel to display the image for this step.
    QLabel *imageLabel = new QLabel();
    /// Loads the image from resources.
    QPixmap pixmap(":/images/step2.png");
    /// Calculates image height as 30% of the main window's height.
    // 获取当前窗口高度的30%作为图片高度 (Original comment: Get 30% of current window height as image height)
    int imgHeight = height() * 0.3;
    /// Scales the pixmap to the calculated height, maintaining aspect ratio, and applies smooth transformation.
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    /// Aligns the image label to the center.
    imageLabel->setAlignment(Qt::AlignCenter);
    /// Sets a minimum height for the image label.
    imageLabel->setMinimumHeight(imgHeight);
    
    /// Adds the image label to its layout.
    imageLayout->addWidget(imageLabel);
    /// Adds the image frame to the main page layout.
    layout->addWidget(imageFrame);
    
    /// Creates a QLabel for the description text of this step.
    // 说明文本 (Original comment: Description text)
    QLabel *descLabel = new QLabel("将止血带固定在肢体近端，距离伤口5-7厘米处。");
    /// Aligns the description label to the center.
    descLabel->setAlignment(Qt::AlignCenter);
    /// Applies custom stylesheet for font size, color, and margin.
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    /// Adds the description label to the layout.
    layout->addWidget(descLabel);
    
    /// Creates a QPushButton to proceed to the next step.
    // 按钮 (Original comment: Button)
    completeBtn2 = new QPushButton("已完成，进入下一步");
    /// Sets an icon for the button from resources.
    completeBtn2->setIcon(QIcon(":/images/next.png"));
    /// Sets the size of the icon.
    completeBtn2->setIconSize(QSize(20, 20));
    /// Sets a fixed size for the button.
    completeBtn2->setFixedSize(220, 50);
    /// Connects the button's clicked signal to the goToStep3 slot.
    connect(completeBtn2, &QPushButton::clicked, this, &MainWindow::goToStep3);
    
    /// Creates a QHBoxLayout to center the button.
    QHBoxLayout *btnLayout = new QHBoxLayout();
    /// Adds a stretchable space to the left of the button.
    btnLayout->addStretch();
    /// Adds the button to its layout.
    btnLayout->addWidget(completeBtn2);
    /// Adds a stretchable space to the right of the button.
    btnLayout->addStretch();
    
    /// Adds the button layout to the main page layout.
    layout->addLayout(btnLayout);
    /// Adds a stretchable space at the bottom of the page layout.
    layout->addStretch();
    
    /// Returns the created widget for this step.
    return widget;
/// Ends the createStep2Widget method.
}

/**
 * @brief Creates and returns the widget for Step 3: Apply Torsion Pressure.
 * This page includes an image, description, a pressure input (SpinBox and Slider), and a progress bar.
 * @return A QWidget pointer to the created step 3 page.
 */
// 创建步骤3页面 - 旋压止血 (Original comment: Create step 3 page - Apply Torsion Pressure)
QWidget *MainWindow::createStep3Widget()
{
    /// Creates a new QWidget to serve as the container for this step.
    QWidget *widget = new QWidget();
    /// Sets an object name for styling purposes.
    widget->setObjectName("stepContainer");
    /// Creates a QVBoxLayout to arrange elements vertically.
    QVBoxLayout *layout = new QVBoxLayout(widget);
    /// Sets the spacing between widgets in the layout.
    layout->setSpacing(20);
    /// Sets the margins around the layout.
    layout->setContentsMargins(30, 30, 30, 30);
    
    /// Creates a QHBoxLayout for the step indicator.
    // 步骤指示器 (Original comment: Step indicator)
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    /// Creates a QFrame to visually group the step numbers.
    QFrame *stepIndicator = new QFrame();
    /// Sets an object name for styling the step indicator.
    stepIndicator->setObjectName("stepIndicator");
    /// Creates a QHBoxLayout for the step numbers within the indicator frame.
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    /// Loops to create 5 step number labels.
    for (int i = 1; i <= 5; i++) {
        /// Creates a QLabel for the current step number.
        QLabel *stepNumber = new QLabel(QString::number(i));
        /// Sets the object name for styling the step number.
        stepNumber->setObjectName("stepNumber");
        /// If it's the third step, also set it as active.
        if (i == 3) stepNumber->setObjectName("stepNumber stepActive");
        /// Adds the step number label to the indicator layout.
        indicatorLayout->addWidget(stepNumber);
        
        /// Adds a connecting line if it's not the last step.
        // 添加连接线（除了最后一个步骤） (Original comment: Add connecting line (except for the last step))
        if (i < 5) {
            /// Creates a QFrame to act as a horizontal line.
            QFrame *line = new QFrame();
            /// Sets the shape of the frame to a horizontal line.
            line->setFrameShape(QFrame::HLine);
            /// Sets the shadow style of the line.
            line->setFrameShadow(QFrame::Sunken);
            /// Sets a fixed width for the line.
            line->setFixedWidth(50);
            /// Adds the line to the indicator layout.
            indicatorLayout->addWidget(line);
        /// Ends the if block for adding lines.
        }
    /// Ends the for loop for creating step indicators.
    }
    
    /// Adds a stretchable space to the left of the step indicator to center it.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator frame to its layout.
    stepIndicatorLayout->addWidget(stepIndicator);
    /// Adds a stretchable space to the right of the step indicator.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator layout to the main page layout.
    layout->addLayout(stepIndicatorLayout);
    
    /// Creates a QLabel for the title of this step.
    // 标题 (Original comment: Title)
    QLabel *titleLabel = new QLabel("旋压止血");
    /// Sets an object name for styling the title label.
    titleLabel->setObjectName("titleLabel");
    /// Aligns the title label to the center.
    titleLabel->setAlignment(Qt::AlignCenter);
    /// Adds the title label to the layout.
    layout->addWidget(titleLabel);
    
    /// Creates a QFrame to contain the image, with styling for border and shadow.
    // 图片容器 - 调整图片高度 (Original comment: Image container - adjust image height)
    QFrame *imageFrame = new QFrame();
    /// Sets the frame shape.
    imageFrame->setFrameShape(QFrame::StyledPanel);
    /// Applies custom stylesheet for background, border, radius, padding, and shadow.
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    /// Creates a QVBoxLayout for the image within its frame.
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    /// Creates a QLabel to display the image for this step.
    QLabel *imageLabel = new QLabel();
    /// Loads the image from resources.
    QPixmap pixmap(":/images/step3.png");
    /// Calculates image height as 30% of the main window's height.
    // 获取当前窗口高度的30%作为图片高度 (Original comment: Get 30% of current window height as image height)
    int imgHeight = height() * 0.3;
    /// Scales the pixmap to the calculated height, maintaining aspect ratio, and applies smooth transformation.
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    /// Aligns the image label to the center.
    imageLabel->setAlignment(Qt::AlignCenter);
    /// Sets a minimum height for the image label.
    imageLabel->setMinimumHeight(imgHeight);
    
    /// Adds the image label to its layout.
    imageLayout->addWidget(imageLabel);
    /// Adds the image frame to the main page layout.
    layout->addWidget(imageFrame);
    
    /// Creates a QLabel for the description text of this step.
    // 说明文本 (Original comment: Description text)
    QLabel *descLabel = new QLabel("旋转止血带上的旋钮，增加压力至止血效果。目标压力值：1000");
    /// Aligns the description label to the center.
    descLabel->setAlignment(Qt::AlignCenter);
    /// Applies custom stylesheet for font size, color, and margin.
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    /// Adds the description label to the layout.
    layout->addWidget(descLabel);
    
    /// Creates a QFrame to act as a control panel for input elements.
    // 输入控制面板 (Original comment: Input control panel)
    QFrame *controlPanel = new QFrame();
    /// Applies custom stylesheet for the control panel's background, border, radius, and padding.
    controlPanel->setStyleSheet("background-color: #f9f9f9; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    /// Creates a QVBoxLayout for elements within the control panel.
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    
    /// Creates a QHBoxLayout for the pressure input label and spin box.
    // 压力输入 (Original comment: Pressure input)
    QHBoxLayout *inputLayout = new QHBoxLayout();
    /// Creates a QLabel for the pressure input field.
    QLabel *inputLabel = new QLabel("当前压力值:");
    /// Sets an object name for styling the input label.
    inputLabel->setObjectName("inputLabel");
    /// Creates a QSpinBox for pressure input.
    pressureInput3 = new QSpinBox();
    /// Sets the range of the spin box (0-1000).
    pressureInput3->setRange(0, 1000);
    /// Sets the single step value for the spin box.
    pressureInput3->setSingleStep(50);
    /// Sets the initial value of the spin box.
    pressureInput3->setValue(0);
    /// Sets a fixed width for the spin box to ensure unit visibility.
    pressureInput3->setFixedWidth(180); // 增加宽度从150到180 (Original comment: Increase width from 150 to 180)
    /// Sets a fixed height for the spin box.
    pressureInput3->setFixedHeight(45);
    /// Aligns the text in the spin box to the center.
    pressureInput3->setAlignment(Qt::AlignCenter);
    /// Sets the button symbols for the spin box (up/down arrows).
    pressureInput3->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    /// Applies custom stylesheet for text color, font size, and font weight.
    pressureInput3->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");
    /// Sets a suffix " mmHg" to be displayed after the value.
    pressureInput3->setSuffix(" mmHg");
    /// Sets a tooltip for the spin box.
    pressureInput3->setToolTip("请输入当前压力值 (0-1000 mmHg)");
    
    /// Connects the spin box's valueChanged signal to the handleStep3Input slot for real-time updates.
    // 实时更新进度条 (Original comment: Real-time update progress bar)
    connect(pressureInput3, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep3Input);
    
    /// Creates a QSlider for an alternative way to input pressure.
    // 增加一个滑块以方便调整值 (Original comment: Add a slider for convenient value adjustment)
    QSlider *slider3 = new QSlider(Qt::Horizontal);
    /// Sets the range of the slider.
    slider3->setRange(0, 1000);
    /// Sets the single step value for the slider.
    slider3->setSingleStep(50);
    /// Sets the page step value for the slider.
    slider3->setPageStep(100);
    /// Sets the initial value of the slider.
    slider3->setValue(0);
    /// Sets a fixed width for the slider.
    slider3->setFixedWidth(400);
    /// Sets a fixed height for the slider.
    slider3->setFixedHeight(30);
    /// Applies custom stylesheet for the slider's groove and handle.
    slider3->setStyleSheet("QSlider::groove:horizontal { height: 8px; background: #ecf0f1; border-radius: 4px; }"
                          "QSlider::handle:horizontal { background: #3498db; border-radius: 8px; width: 16px; margin: -4px 0; }");
    
    /// Connects the slider's valueChanged signal to the spin box's setValue slot.
    // 连接滑块和输入框 (Original comment: Connect slider and input box)
    connect(slider3, &QSlider::valueChanged, pressureInput3, &QSpinBox::setValue);
    /// Connects the spin box's valueChanged signal to the slider's setValue slot.
    connect(pressureInput3, QOverload<int>::of(&QSpinBox::valueChanged), slider3, &QSlider::setValue);
    
    /// Adds a stretchable space to the left of the input elements to center them.
    inputLayout->addStretch();
    /// Adds the input label to the input layout.
    inputLayout->addWidget(inputLabel);
    /// Adds the pressure spin box to the input layout.
    inputLayout->addWidget(pressureInput3);
    /// Adds a stretchable space to the right of the input elements.
    inputLayout->addStretch();
    
    /// Adds the input layout to the control panel layout.
    controlLayout->addLayout(inputLayout);
    /// Adds the slider to the control panel layout, centered horizontally.
    controlLayout->addWidget(slider3, 0, Qt::AlignCenter);
    
    /// Creates a QVBoxLayout for the progress bar and its label.
    // 进度条 (Original comment: Progress bar)
    QVBoxLayout *progressLayout = new QVBoxLayout();
    /// Creates a QLabel for the progress bar.
    QLabel *progressLabel = new QLabel("压力进度:");
    /// Aligns the progress label to the left.
    progressLabel->setAlignment(Qt::AlignLeft);
    /// Sets an object name for styling the progress label.
    progressLabel->setObjectName("inputLabel");
    /// Adds the progress label to its layout.
    progressLayout->addWidget(progressLabel);
    
    /// Creates a QProgressBar to display the pressure progress.
    progressBar3 = new QProgressBar();
    /// Sets the range of the progress bar.
    progressBar3->setRange(0, 1000);
    /// Sets the initial value of the progress bar.
    progressBar3->setValue(0);
    /// Makes the text on the progress bar visible.
    progressBar3->setTextVisible(true);
    /// Sets the format of the text displayed on the progress bar.
    progressBar3->setFormat("%v / 1000 mmHg");
    /// Sets a fixed width for the progress bar.
    // 调整进度条高度 (Original comment: Adjust progress bar height - actually width and height are set here)
    progressBar3->setFixedWidth(600);
    /// Sets a fixed height for the progress bar.
    progressBar3->setFixedHeight(40);
    
    /// Adds the progress bar to its layout.
    progressLayout->addWidget(progressBar3);
    
    /// Creates a QHBoxLayout for progress information labels (min/max values).
    // 添加进度说明 (Original comment: Add progress description)
    QHBoxLayout *progressInfoLayout = new QHBoxLayout();
    /// Creates a QLabel for the minimum progress value.
    QLabel *minLabel = new QLabel("0");
    /// Applies custom stylesheet for the minimum value label.
    minLabel->setStyleSheet("color: #7f8c8d; font-size: 16px;");
    /// Creates a QLabel for the maximum progress value.
    QLabel *maxLabel = new QLabel("1000");
    /// Applies custom stylesheet for the maximum value label.
    maxLabel->setStyleSheet("color: #2ecc71; font-weight: bold; font-size: 16px;");
    /// Adds the minimum value label to the progress info layout.
    progressInfoLayout->addWidget(minLabel);
    /// Adds a stretchable space between min and max labels.
    progressInfoLayout->addStretch();
    /// Adds the maximum value label to the progress info layout.
    progressInfoLayout->addWidget(maxLabel);
    /// Adds the progress info layout to the progress layout.
    progressLayout->addLayout(progressInfoLayout);
    
    /// Adds the progress layout to the control panel layout.
    controlLayout->addLayout(progressLayout);
    /// Adds the control panel to the main page layout.
    layout->addWidget(controlPanel);
    
    /// Adds a stretchable space at the bottom of the page layout.
    layout->addStretch();
    
    /// Returns the created widget for this step.
    return widget;
/// Ends the createStep3Widget method.
}

/**
 * @brief Creates and returns the widget for Step 4: Automatic Pneumatic Hemostasis.
 * This page includes an image, description, a pressure input (SpinBox and Slider), and a progress bar.
 * @return A QWidget pointer to the created step 4 page.
 */
// 创建步骤4页面 - 自动气压止血 (Original comment: Create step 4 page - Automatic Pneumatic Hemostasis)
QWidget *MainWindow::createStep4Widget()
{
    /// Creates a new QWidget to serve as the container for this step.
    QWidget *widget = new QWidget();
    /// Sets an object name for styling purposes.
    widget->setObjectName("stepContainer");
    /// Creates a QVBoxLayout to arrange elements vertically.
    QVBoxLayout *layout = new QVBoxLayout(widget);
    /// Sets the spacing between widgets in the layout.
    layout->setSpacing(20);
    /// Sets the margins around the layout.
    layout->setContentsMargins(30, 30, 30, 30);
    
    /// Creates a QHBoxLayout for the step indicator.
    // 步骤指示器 (Original comment: Step indicator)
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    /// Creates a QFrame to visually group the step numbers.
    QFrame *stepIndicator = new QFrame();
    /// Sets an object name for styling the step indicator.
    stepIndicator->setObjectName("stepIndicator");
    /// Creates a QHBoxLayout for the step numbers within the indicator frame.
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    /// Loops to create 5 step number labels.
    for (int i = 1; i <= 5; i++) {
        /// Creates a QLabel for the current step number.
        QLabel *stepNumber = new QLabel(QString::number(i));
        /// Sets the object name for styling the step number.
        stepNumber->setObjectName("stepNumber");
        /// If it's the fourth step, also set it as active.
        if (i == 4) stepNumber->setObjectName("stepNumber stepActive");
        /// Adds the step number label to the indicator layout.
        indicatorLayout->addWidget(stepNumber);
        
        /// Adds a connecting line if it's not the last step.
        // 添加连接线（除了最后一个步骤） (Original comment: Add connecting line (except for the last step))
        if (i < 5) {
            /// Creates a QFrame to act as a horizontal line.
            QFrame *line = new QFrame();
            /// Sets the shape of the frame to a horizontal line.
            line->setFrameShape(QFrame::HLine);
            /// Sets the shadow style of the line.
            line->setFrameShadow(QFrame::Sunken);
            /// Sets a fixed width for the line.
            line->setFixedWidth(50);
            /// Adds the line to the indicator layout.
            indicatorLayout->addWidget(line);
        /// Ends the if block for adding lines.
        }
    /// Ends the for loop for creating step indicators.
    }
    
    /// Adds a stretchable space to the left of the step indicator to center it.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator frame to its layout.
    stepIndicatorLayout->addWidget(stepIndicator);
    /// Adds a stretchable space to the right of the step indicator.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator layout to the main page layout.
    layout->addLayout(stepIndicatorLayout);
    
    /// Creates a QLabel for the title of this step.
    // 标题 (Original comment: Title)
    QLabel *titleLabel = new QLabel("自动气压止血");
    /// Sets an object name for styling the title label.
    titleLabel->setObjectName("titleLabel");
    /// Aligns the title label to the center.
    titleLabel->setAlignment(Qt::AlignCenter);
    /// Adds the title label to the layout.
    layout->addWidget(titleLabel);
    
    /// Creates a QFrame to contain the image, with styling for border and shadow.
    // 图片容器 - 调整图片高度 (Original comment: Image container - adjust image height)
    QFrame *imageFrame = new QFrame();
    /// Sets the frame shape.
    imageFrame->setFrameShape(QFrame::StyledPanel);
    /// Applies custom stylesheet for background, border, radius, padding, and shadow.
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    /// Creates a QVBoxLayout for the image within its frame.
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    /// Creates a QLabel to display the image for this step.
    QLabel *imageLabel = new QLabel();
    /// Loads the image from resources.
    QPixmap pixmap(":/images/step4.png");
    /// Calculates image height as 30% of the main window's height.
    // 获取当前窗口高度的30%作为图片高度 (Original comment: Get 30% of current window height as image height)
    int imgHeight = height() * 0.3;
    /// Scales the pixmap to the calculated height, maintaining aspect ratio, and applies smooth transformation.
    imageLabel->setPixmap(pixmap.scaled(imgHeight * 1.5, imgHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    /// Aligns the image label to the center.
    imageLabel->setAlignment(Qt::AlignCenter);
    /// Sets a minimum height for the image label.
    imageLabel->setMinimumHeight(imgHeight);
    
    /// Adds the image label to its layout.
    imageLayout->addWidget(imageLabel);
    /// Adds the image frame to the main page layout.
    layout->addWidget(imageFrame);
    
    /// Creates a QLabel for the description text of this step.
    // 说明文本 (Original comment: Description text)
    QLabel *descLabel = new QLabel("启动自动气压系统，增加压力至2000，确保完全止血。");
    /// Aligns the description label to the center.
    descLabel->setAlignment(Qt::AlignCenter);
    /// Applies custom stylesheet for font size, color, and margin.
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    /// Adds the description label to the layout.
    layout->addWidget(descLabel);
    
    /// Creates a QFrame to act as a control panel for input elements.
    // 输入控制面板 (Original comment: Input control panel)
    QFrame *controlPanel = new QFrame();
    /// Applies custom stylesheet for the control panel's background, border, radius, and padding.
    controlPanel->setStyleSheet("background-color: #f9f9f9; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    /// Creates a QVBoxLayout for elements within the control panel.
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    
    /// Creates a QHBoxLayout for the pressure input label and spin box.
    // 压力输入 (Original comment: Pressure input)
    QHBoxLayout *inputLayout = new QHBoxLayout();
    /// Creates a QLabel for the pressure input field.
    QLabel *inputLabel = new QLabel("当前压力值:");
    /// Sets an object name for styling the input label.
    inputLabel->setObjectName("inputLabel");
    /// Creates a QSpinBox for pressure input.
    pressureInput4 = new QSpinBox();
    /// Sets the range of the spin box (1000-2000).
    pressureInput4->setRange(1000, 2000);
    /// Sets the single step value for the spin box.
    pressureInput4->setSingleStep(50);
    /// Sets the initial value of the spin box.
    pressureInput4->setValue(1000);
    /// Sets a fixed width for the spin box to ensure unit visibility.
    pressureInput4->setFixedWidth(180); // 增加宽度从150到180 (Original comment: Increase width from 150 to 180)
    /// Sets a fixed height for the button.
    pressureInput4->setFixedHeight(45);
    /// Aligns the text in the spin box to the center.
    pressureInput4->setAlignment(Qt::AlignCenter);
    /// Sets the button symbols for the spin box (up/down arrows).
    pressureInput4->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    /// Applies custom stylesheet for text color, font size, and font weight.
    pressureInput4->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");
    /// Sets a suffix " mmHg" to be displayed after the value.
    pressureInput4->setSuffix(" mmHg");
    /// Sets a tooltip for the spin box.
    pressureInput4->setToolTip("请输入当前压力值 (1000-2000 mmHg)");
    
    /// Connects the spin box's valueChanged signal to the handleStep4Input slot for real-time updates.
    // 实时更新进度条 (Original comment: Real-time update progress bar)
    connect(pressureInput4, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep4Input);
    
    /// Creates a QSlider for an alternative way to input pressure.
    // 增加一个滑块以方便调整值 (Original comment: Add a slider for convenient value adjustment)
    QSlider *slider4 = new QSlider(Qt::Horizontal);
    /// Sets the range of the slider.
    slider4->setRange(1000, 2000);
    /// Sets the single step value for the slider.
    slider4->setSingleStep(50);
    /// Sets the page step value for the slider.
    slider4->setPageStep(100);
    /// Sets the initial value of the slider.
    slider4->setValue(1000);
    /// Sets a fixed width for the slider.
    slider4->setFixedWidth(400);
    /// Sets a fixed height for the slider.
    slider4->setFixedHeight(30);
    /// Applies custom stylesheet for the slider's groove and handle.
    slider4->setStyleSheet("QSlider::groove:horizontal { height: 8px; background: #ecf0f1; border-radius: 4px; }"
                          "QSlider::handle:horizontal { background: #3498db; border-radius: 8px; width: 16px; margin: -4px 0; }");
    
    /// Connects the slider's valueChanged signal to the spin box's setValue slot.
    // 连接滑块和输入框 (Original comment: Connect slider and input box)
    connect(slider4, &QSlider::valueChanged, pressureInput4, &QSpinBox::setValue);
    /// Connects the spin box's valueChanged signal to the slider's setValue slot.
    connect(pressureInput4, QOverload<int>::of(&QSpinBox::valueChanged), slider4, &QSlider::setValue);
    
    /// Adds a stretchable space to the left of the input elements to center them.
    inputLayout->addStretch();
    /// Adds the input label to the input layout.
    inputLayout->addWidget(inputLabel);
    /// Adds the pressure spin box to the input layout.
    inputLayout->addWidget(pressureInput4);
    /// Adds a stretchable space to the right of the input elements.
    inputLayout->addStretch();
    
    /// Adds the input layout to the control panel layout.
    controlLayout->addLayout(inputLayout);
    /// Adds the slider to the control panel layout, centered horizontally.
    controlLayout->addWidget(slider4, 0, Qt::AlignCenter);
    
    /// Creates a QVBoxLayout for the progress bar and its label.
    // 进度条 (Original comment: Progress bar)
    QVBoxLayout *progressLayout = new QVBoxLayout();
    /// Creates a QLabel for the progress bar.
    QLabel *progressLabel = new QLabel("压力进度:");
    /// Aligns the progress label to the left.
    progressLabel->setAlignment(Qt::AlignLeft);
    /// Sets an object name for styling the progress label.
    progressLabel->setObjectName("inputLabel");
    /// Adds the progress label to its layout.
    progressLayout->addWidget(progressLabel);
    
    /// Creates a QProgressBar to display the pressure progress.
    progressBar4 = new QProgressBar();
    /// Sets the range of the progress bar.
    progressBar4->setRange(1000, 2000);
    /// Sets the initial value of the progress bar.
    progressBar4->setValue(1000);
    /// Makes the text on the progress bar visible.
    progressBar4->setTextVisible(true);
    /// Sets the format of the text displayed on the progress bar.
    progressBar4->setFormat("%v / 2000 mmHg");
    /// Sets a fixed width for the progress bar.
    // 调整进度条高度 (Original comment: Adjust progress bar height - actually width and height are set here)
    progressBar4->setFixedWidth(600);
    /// Sets a fixed height for the progress bar.
    progressBar4->setFixedHeight(40);
    
    /// Adds the progress bar to its layout.
    progressLayout->addWidget(progressBar4);
    
    /// Creates a QHBoxLayout for progress information labels (min/max values).
    // 添加进度说明 (Original comment: Add progress description)
    QHBoxLayout *progressInfoLayout = new QHBoxLayout();
    /// Creates a QLabel for the minimum progress value.
    QLabel *minLabel = new QLabel("1000");
    /// Applies custom stylesheet for the minimum value label.
    minLabel->setStyleSheet("color: #f39c12; font-size: 16px;");
    /// Creates a QLabel for the maximum progress value.
    QLabel *maxLabel = new QLabel("2000");
    /// Applies custom stylesheet for the maximum value label.
    maxLabel->setStyleSheet("color: #2ecc71; font-weight: bold; font-size: 16px;");
    /// Adds the minimum value label to the progress info layout.
    progressInfoLayout->addWidget(minLabel);
    /// Adds a stretchable space between min and max labels.
    progressInfoLayout->addStretch();
    /// Adds the maximum value label to the progress info layout.
    progressInfoLayout->addWidget(maxLabel);
    /// Adds the progress info layout to the progress layout.
    progressLayout->addLayout(progressInfoLayout);
    
    /// Adds the progress layout to the control panel layout.
    controlLayout->addLayout(progressLayout);
    /// Adds the control panel to the main page layout.
    layout->addWidget(controlPanel);
    
    /// Adds a stretchable space at the bottom of the page layout.
    layout->addStretch();
    
    /// Returns the created widget for this step.
    return widget;
/// Ends the createStep4Widget method.
}

/**
 * @brief Creates and returns the widget for Step 5: Monitor Pressure.
 * This page includes an image, description, a pressure input (SpinBox and Slider), and a real-time chart.
 * @return A QWidget pointer to the created step 5 page.
 */
// 创建步骤5页面 - 监测压力 (Original comment: Create step 5 page - Monitor Pressure)
QWidget *MainWindow::createStep5Widget()
{
    /// Creates a new QWidget to serve as the container for this step.
    QWidget *widget = new QWidget();
    /// Sets an object name for styling purposes.
    widget->setObjectName("stepContainer");
    /// Creates a QVBoxLayout to arrange elements vertically.
    QVBoxLayout *layout = new QVBoxLayout(widget);
    /// Sets the spacing between widgets in the layout.
    layout->setSpacing(20);
    /// Sets the margins around the layout.
    layout->setContentsMargins(30, 30, 30, 30);
    
    /// Creates a QHBoxLayout for the step indicator.
    // 步骤指示器 (Original comment: Step indicator)
    QHBoxLayout *stepIndicatorLayout = new QHBoxLayout();
    /// Creates a QFrame to visually group the step numbers.
    QFrame *stepIndicator = new QFrame();
    /// Sets an object name for styling the step indicator.
    stepIndicator->setObjectName("stepIndicator");
    /// Creates a QHBoxLayout for the step numbers within the indicator frame.
    QHBoxLayout *indicatorLayout = new QHBoxLayout(stepIndicator);
    
    /// Loops to create 5 step number labels.
    for (int i = 1; i <= 5; i++) {
        /// Creates a QLabel for the current step number.
        QLabel *stepNumber = new QLabel(QString::number(i));
        /// Sets the object name for styling the step number.
        stepNumber->setObjectName("stepNumber");
        /// If it's the fifth step, also set it as active.
        if (i == 5) stepNumber->setObjectName("stepNumber stepActive");
        /// Adds the step number label to the indicator layout.
        indicatorLayout->addWidget(stepNumber);
        
        /// Adds a connecting line if it's not the last step.
        // 添加连接线（除了最后一个步骤） (Original comment: Add connecting line (except for the last step))
        if (i < 5) {
            /// Creates a QFrame to act as a horizontal line.
            QFrame *line = new QFrame();
            /// Sets the shape of the frame to a horizontal line.
            line->setFrameShape(QFrame::HLine);
            /// Sets the shadow style of the line.
            line->setFrameShadow(QFrame::Sunken);
            /// Sets a fixed width for the line.
            line->setFixedWidth(50);
            /// Adds the line to the indicator layout.
            indicatorLayout->addWidget(line);
        /// Ends the if block for adding lines.
        }
    /// Ends the for loop for creating step indicators.
    }
    
    /// Adds a stretchable space to the left of the step indicator to center it.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator frame to its layout.
    stepIndicatorLayout->addWidget(stepIndicator);
    /// Adds a stretchable space to the right of the step indicator.
    stepIndicatorLayout->addStretch();
    /// Adds the step indicator layout to the main page layout.
    layout->addLayout(stepIndicatorLayout);
    
    /// Creates a QLabel for the title of this step.
    // 标题 (Original comment: Title)
    QLabel *titleLabel = new QLabel("监测血压");
    /// Sets an object name for styling the title label.
    titleLabel->setObjectName("titleLabel");
    /// Aligns the title label to the center.
    titleLabel->setAlignment(Qt::AlignCenter);
    /// Adds the title label to the layout.
    layout->addWidget(titleLabel);
    
    /// Creates a QHBoxLayout to arrange the image and control panel side-by-side.
    // 图片和控制面板水平布局 - 优化布局 (Original comment: Horizontal layout for image and control panel - optimized layout)
    QHBoxLayout *contentLayout = new QHBoxLayout();
    
    /// Creates a QFrame for the image on the left side.
    // 左侧图片 - 调整图片高度 (Original comment: Left image - adjust image height)
    QFrame *imageFrame = new QFrame();
    /// Sets the frame shape.
    imageFrame->setFrameShape(QFrame::StyledPanel);
    /// Applies custom stylesheet for background, border, radius, padding, and shadow.
    imageFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    /// Creates a QVBoxLayout for elements within the image frame.
    QVBoxLayout *imageLayout = new QVBoxLayout(imageFrame);
    
    /// Creates a QLabel to display the image for this step.
    QLabel *imageLabel = new QLabel();
    /// Loads the image from resources.
    QPixmap pixmap(":/images/step5.png");
    
    /// Gets the original dimensions of the image to maintain aspect ratio.
    // 获取图片原始尺寸，保持宽高比并确保完全显示 (Original comment: Get original image dimensions, maintain aspect ratio and ensure full display)
    int imgWidth = pixmap.width();
    /// Original image width.
    int imgHeight = pixmap.height();
    /// Original image height.
    double aspectRatio = (double)imgWidth / imgHeight;
    /// Aspect ratio of the image.
    
    /// Sets the display height of the image to 25% of the main window's height.
    // 设置图片高度为窗口高度的25%，宽度相应调整以保持宽高比 (Original comment: Set image height to 25% of window height, width adjusted accordingly to maintain aspect ratio)
    int displayHeight = height() * 0.25;
    /// Calculates the display width based on the display height and aspect ratio.
    int displayWidth = displayHeight * aspectRatio;
    
    /// Sets the pixmap to the image label, scaled while keeping aspect ratio and using smooth transformation.
    // 设置图片并保持宽高比 (Original comment: Set image and maintain aspect ratio)
    imageLabel->setPixmap(pixmap.scaled(displayWidth, displayHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    /// Aligns the image label to the center.
    imageLabel->setAlignment(Qt::AlignCenter);
    /// Sets a minimum size for the image label.
    imageLabel->setMinimumSize(displayWidth, displayHeight);
    /// Sets the size policy to fixed, so it doesn't expand.
    imageLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    
    /// Adds the image label to its layout.
    imageLayout->addWidget(imageLabel);
    
    /// Creates a QLabel for the description text below the image.
    // 说明文本 (Original comment: Description text)
    QLabel *descLabel = new QLabel("请持续监测止血带压力，并观察伤口出血情况。\n当压力低于初始值的50%时，会发出警告。");
    /// Aligns the description label to the center.
    descLabel->setAlignment(Qt::AlignCenter);
    /// Applies custom stylesheet for font size, color, and margin.
    descLabel->setStyleSheet("font-size: 14px; color: #7f8c8d; margin: 10px;");
    /// Adds the description label to the image layout.
    imageLayout->addWidget(descLabel);
    
    /// Adds the image frame to the content layout.
    contentLayout->addWidget(imageFrame);
    
    /// Creates a QFrame for the control panel on the right side.
    // 右侧控制面板 (Original comment: Right control panel)
    QFrame *controlPanel = new QFrame();
    /// Applies custom stylesheet for the control panel's background, border, radius, and padding.
    controlPanel->setStyleSheet("background-color: #f9f9f9; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    /// Creates a QVBoxLayout for elements within the control panel.
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    
    /// Creates a QHBoxLayout for the pressure input label and spin box.
    // 压力输入 (Original comment: Pressure input)
    QHBoxLayout *inputLayout = new QHBoxLayout();
    /// Creates a QLabel for the pressure input field.
    QLabel *inputLabel = new QLabel("当前压力值:");
    /// Sets an object name for styling the input label.
    inputLabel->setObjectName("inputLabel");
    /// Creates a QSpinBox for pressure input.
    pressureInput5 = new QSpinBox();
    /// Sets the range of the spin box (0-2000).
    pressureInput5->setRange(0, 2000);
    /// Sets the single step value for the spin box.
    pressureInput5->setSingleStep(50);
    /// Sets the initial value of the spin box.
    pressureInput5->setValue(1900);
    /// Sets a fixed width for the spin box to ensure unit visibility.
    pressureInput5->setFixedWidth(180); // 增加宽度从150到180 (Original comment: Increase width from 150 to 180)
    /// Sets a fixed height for the spin box.
    pressureInput5->setFixedHeight(45);
    /// Aligns the text in the spin box to the center.
    pressureInput5->setAlignment(Qt::AlignCenter);
    /// Sets the button symbols for the spin box (up/down arrows).
    pressureInput5->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    /// Applies custom stylesheet for text color, font size, and font weight.
    pressureInput5->setStyleSheet("color: #000000; font-size: 18px; font-weight: bold;");
    /// Sets a suffix " mmHg" to be displayed after the value.
    pressureInput5->setSuffix(" mmHg");
    /// Sets a tooltip for the spin box.
    pressureInput5->setToolTip("请输入当前压力值 (0-2000 mmHg)");
    
    /// Connects the spin box's valueChanged signal to the handleStep5Input slot for real-time chart updates.
    // 实时更新图表 (Original comment: Real-time update chart)
    connect(pressureInput5, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::handleStep5Input);
    
    /// Creates a QSlider for an alternative way to input pressure.
    // 增加一个滑块以方便调整值 (Original comment: Add a slider for convenient value adjustment)
    QSlider *slider5 = new QSlider(Qt::Horizontal);
    /// Sets the range of the slider.
    slider5->setRange(0, 2000);
    /// Sets the single step value for the slider.
    slider5->setSingleStep(50);
    /// Sets the page step value for the slider.
    slider5->setPageStep(100);
    /// Sets the initial value of the slider.
    slider5->setValue(1900);
    /// Sets a fixed width for the slider.
    slider5->setFixedWidth(300);
    /// Sets a fixed height for the slider.
    slider5->setFixedHeight(30);
    /// Applies custom stylesheet for the slider's groove and handle.
    slider5->setStyleSheet("QSlider::groove:horizontal { height: 8px; background: #ecf0f1; border-radius: 4px; }"
                          "QSlider::handle:horizontal { background: #3498db; border-radius: 8px; width: 16px; margin: -4px 0; }");
    
    /// Connects the slider's valueChanged signal to the spin box's setValue slot.
    // 连接滑块和输入框 (Original comment: Connect slider and input box)
    connect(slider5, &QSlider::valueChanged, pressureInput5, &QSpinBox::setValue);
    /// Connects the spin box's valueChanged signal to the slider's setValue slot.
    connect(pressureInput5, QOverload<int>::of(&QSpinBox::valueChanged), slider5, &QSlider::setValue);
    
    /// Adds the input label to the input layout.
    inputLayout->addWidget(inputLabel);
    /// Adds the pressure spin box to the input layout.
    inputLayout->addWidget(pressureInput5);
    
    /// Adds the input layout to the control panel layout.
    controlLayout->addLayout(inputLayout);
    /// Adds the slider to the control panel layout, centered horizontally.
    controlLayout->addWidget(slider5, 0, Qt::AlignCenter);
    
    /// Adds the control panel to the content layout.
    contentLayout->addWidget(controlPanel);
    /// Adds the content layout (image + control panel) to the main page layout.
    layout->addLayout(contentLayout);
    
    /// Creates a QFrame to contain the chart.
    // 图表 (Original comment: Chart)
    QFrame *chartFrame = new QFrame();
    /// Applies custom stylesheet for the chart frame's background, border, and radius.
    chartFrame->setStyleSheet("background-color: white; border-radius: 8px; border: 1px solid #dcdcdc; padding: 15px;");
    /// Creates a QVBoxLayout for elements within the chart frame.
    QVBoxLayout *chartLayout = new QVBoxLayout(chartFrame);
    
    /// Creates a QLabel for the chart title.
    QLabel *chartTitle = new QLabel("压力监测图表");
    /// Applies custom stylesheet for the chart title's font size, weight, and color.
    chartTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50;");
    /// Aligns the chart title to the center.
    chartTitle->setAlignment(Qt::AlignCenter);
    /// Adds the chart title to the chart layout.
    chartLayout->addWidget(chartTitle);
    
    /// Creates a QLineSeries to display pressure values over time.
    series = new QLineSeries();
    /// Sets the name of the series, which may appear in a legend.
    series->setName("压力值");
    
    /// Creates a QPen to style the line series.
    // 设置线条样式 (Original comment: Set line style)
    QPen pen(QColor("#3498db"));
    /// Sets the width of the line.
    pen.setWidth(3);
    /// Applies the pen to the series.
    series->setPen(pen);
    
    /// Creates a QChart object.
    chart = new QChart();
    /// Adds the line series to the chart.
    chart->addSeries(series);
    /// Sets the chart title (currently empty as a separate label is used).
    chart->setTitle("");
    /// Enables animations for series changes.
    chart->setAnimationOptions(QChart::SeriesAnimations);
    /// Makes the chart legend visible.
    chart->legend()->setVisible(true);
    /// Aligns the legend to the bottom of the chart.
    chart->legend()->setAlignment(Qt::AlignBottom);
    
    /// Creates a QValueAxis for the X-axis (time points).
    axisX = new QValueAxis();
    /// Sets the title text for the X-axis.
    axisX->setTitleText("时间点");
    /// Sets the initial range for the X-axis.
    axisX->setRange(0, 10);
    /// Sets the number of ticks on the X-axis.
    axisX->setTickCount(11);
    /// Sets the label format for the X-axis (integers).
    axisX->setLabelFormat("%d");
    
    // 创建Y轴
    axisY = new QValueAxis();
    axisY->setTitleText("压力值 (mmHg)");
    axisY->setRange(0, 2000);
    axisY->setTickCount(11);
    axisY->setLabelFormat("%d");
    
    // 添加轴到图表
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisX);
    series->attachAxis(axisY);
    
    // 创建图表视图
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setFixedHeight(300);
    
    chartLayout->addWidget(chartView);
    layout->addWidget(chartFrame);
    layout->addStretch();
    
    // 初始化数据
    initialValue = 1900;
    dataPointCounter = 0;
    pressureData.clear();
    
    return widget;
}

void MainWindow::goToStep2()
{
    stackedWidget->setCurrentIndex(1);
}

void MainWindow::goToStep3()
{
    pressureInput3->setValue(0);
    progressBar3->setValue(0);
    stackedWidget->setCurrentIndex(2);
}

void MainWindow::handleStep3Input(int value)
{
    progressBar3->setValue(value);
    
    if (value >= 1000) {
        progressBar3->setStyleSheet("QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #2ecc71, stop:1 #27ae60); }");
        
        QTimer::singleShot(500, this, [this]() {
            pressureInput4->setValue(1000);
            progressBar4->setValue(1000);
            stackedWidget->setCurrentIndex(3);
        });
    } else if (value >= 500) {
        progressBar3->setStyleSheet("QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f39c12, stop:1 #e67e22); }");
    } else {
        progressBar3->setStyleSheet("QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #e74c3c, stop:1 #c0392b); }");
    }
}

void MainWindow::handleStep4Input(int value)
{
    progressBar4->setValue(value);
    
    if (value >= 2000) {
        progressBar4->setStyleSheet("QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #2ecc71, stop:1 #27ae60); }");
        
        QTimer::singleShot(500, this, [this]() {
            initialValue = 1900;
            dataPointCounter = 0;
            pressureData.clear();
            pressureInput5->setValue(initialValue);
            
            series->clear();
            series->append(0, initialValue);
            pressureData.append(QPointF(0, initialValue));
            dataPointCounter = 1;
            
            stackedWidget->setCurrentIndex(4);
        });
    } else if (value >= 1500) {
        progressBar4->setStyleSheet("QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f39c12, stop:1 #e67e22); }");
    } else {
        progressBar4->setStyleSheet("QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #e74c3c, stop:1 #c0392b); }");
    }
}

void MainWindow::handleStep5Input(int value)
{
    series->append(dataPointCounter, value);
    pressureData.append(QPointF(dataPointCounter, value));
    dataPointCounter++;
    
    if (dataPointCounter > 10) {
        axisX->setRange(dataPointCounter - 10, dataPointCounter);
    }
    
    if (initialValue > 0 && value < initialValue * 0.5) {
        showAlert();
    }
}

void MainWindow::showAlert()
{
    QMessageBox msgBox;
    msgBox.setWindowTitle("压力警告");
    msgBox.setText("警告：止血带压力已降至初始值的50%以下！");
    msgBox.setDetailedText("当前压力过低，请检查止血带是否松动或需要重新调整。");
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}
