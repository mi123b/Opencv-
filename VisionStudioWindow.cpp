#include "VisionStudioWindow.h"

#include <QAction>
#include <QDockWidget>
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QHeaderView>
#include <QImage>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPixmap>
#include <QScrollArea>
#include <QSplitter>
#include <QStatusBar>
#include <QToolBar>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QFont>
#include <QDateTime>

VisionStudioWindow::VisionStudioWindow(QWidget *parent)
    : QMainWindow(parent),
      toolList_(nullptr),
      propertyTree_(nullptr),
      logText_(nullptr),
      originalView_(nullptr),
      processedView_(nullptr),
      workflowView_(nullptr),
      workflowScene_(nullptr),
      nodeCounter_(0)
{
    setWindowTitle(QStringLiteral("VisionStudio - Machine Vision Platform"));
    resize(1500, 950);
    setMinimumSize(1100, 700);

    buildMenus();
    buildToolBox();
    buildPropertyPanel();
    buildLogPanel();
    buildWorkspace();

    statusBar()->showMessage(QStringLiteral("就绪"));
    appendLog(QStringLiteral("VisionStudio 启动成功。"));
    appendLog(QStringLiteral("基于原 Opencv- 项目改造，保留原有 OpenCV 算法基础。"));

    connect(toolList_, &QListWidget::itemDoubleClicked,
            this, [this](QListWidgetItem *item) {
        if (!item) return;
        addWorkflowNode(item->text());
        executeTool(item->text());
    });
    connect(toolList_, &QListWidget::currentItemChanged,
            this, [this]() { onToolSelected(); });
}

void VisionStudioWindow::buildMenus()
{
    QMenu *fileMenu = menuBar()->addMenu(QStringLiteral("文件"));
    QAction *openAction = fileMenu->addAction(QStringLiteral("打开图像"));
    QAction *saveAction = fileMenu->addAction(QStringLiteral("保存处理结果"));
    QAction *restoreAction = fileMenu->addAction(QStringLiteral("恢复原图"));
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction(QStringLiteral("退出"));

    connect(openAction, &QAction::triggered, this, &VisionStudioWindow::openImage);
    connect(saveAction, &QAction::triggered, this, &VisionStudioWindow::saveImage);
    connect(restoreAction, &QAction::triggered, this, &VisionStudioWindow::restoreImage);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    QMenu *workflowMenu = menuBar()->addMenu(QStringLiteral("流程"));
    QAction *addNodeAction = workflowMenu->addAction(QStringLiteral("添加所选工具节点"));
    QAction *runAction = workflowMenu->addAction(QStringLiteral("运行所选工具"));
    connect(addNodeAction, &QAction::triggered, this, &VisionStudioWindow::addSelectedTool);
    connect(runAction, &QAction::triggered, this, &VisionStudioWindow::runSelectedTool);

    menuBar()->addMenu(QStringLiteral("视图"));
    menuBar()->addMenu(QStringLiteral("设置"));
    menuBar()->addMenu(QStringLiteral("帮助"));

    QToolBar *toolbar = addToolBar(QStringLiteral("主工具栏"));
    toolbar->setMovable(false);
    QAction *openTool = toolbar->addAction(QStringLiteral("打开图像"));
    QAction *saveTool = toolbar->addAction(QStringLiteral("保存"));
    QAction *restoreTool = toolbar->addAction(QStringLiteral("恢复原图"));
    toolbar->addSeparator();
    QAction *addTool = toolbar->addAction(QStringLiteral("添加节点"));
    QAction *runTool = toolbar->addAction(QStringLiteral("运行"));

    connect(openTool, &QAction::triggered, this, &VisionStudioWindow::openImage);
    connect(saveTool, &QAction::triggered, this, &VisionStudioWindow::saveImage);
    connect(restoreTool, &QAction::triggered, this, &VisionStudioWindow::restoreImage);
    connect(addTool, &QAction::triggered, this, &VisionStudioWindow::addSelectedTool);
    connect(runTool, &QAction::triggered, this, &VisionStudioWindow::runSelectedTool);
}

void VisionStudioWindow::buildToolBox()
{
    QDockWidget *dock = new QDockWidget(QStringLiteral("视觉工具箱"), this);
    dock->setObjectName(QStringLiteral("VisionToolBox"));
    toolList_ = new QListWidget(dock);
    toolList_->addItems({
        QStringLiteral("图像读取"),
        QStringLiteral("灰度处理"),
        QStringLiteral("高斯滤波"),
        QStringLiteral("中值滤波"),
        QStringLiteral("双边滤波"),
        QStringLiteral("阈值分割"),
        QStringLiteral("反向阈值"),
        QStringLiteral("Canny边缘检测"),
        QStringLiteral("膨胀"),
        QStringLiteral("腐蚀"),
        QStringLiteral("开运算"),
        QStringLiteral("闭运算"),
        QStringLiteral("轮廓检测"),
        QStringLiteral("恢复原图")
    });
    dock->setWidget(toolList_);
    dock->setMinimumWidth(190);
    addDockWidget(Qt::LeftDockWidgetArea, dock);
}

void VisionStudioWindow::buildPropertyPanel()
{
    QDockWidget *dock = new QDockWidget(QStringLiteral("参数设置"), this);
    dock->setObjectName(QStringLiteral("ToolPropertyPanel"));
    propertyTree_ = new QTreeWidget(dock);
    propertyTree_->setColumnCount(2);
    propertyTree_->setHeaderLabels({QStringLiteral("参数"), QStringLiteral("当前值")});
    propertyTree_->header()->setSectionResizeMode(QHeaderView::Stretch);

    auto *category = new QTreeWidgetItem(propertyTree_,
        {QStringLiteral("当前工具"), QStringLiteral("未选择")});
    new QTreeWidgetItem(category, {QStringLiteral("说明"), QStringLiteral("双击工具箱中的工具添加并执行")});
    category->setExpanded(true);

    dock->setWidget(propertyTree_);
    dock->setMinimumWidth(250);
    addDockWidget(Qt::RightDockWidgetArea, dock);
}

void VisionStudioWindow::buildLogPanel()
{
    QDockWidget *dock = new QDockWidget(QStringLiteral("运行日志"), this);
    dock->setObjectName(QStringLiteral("VisionLogPanel"));
    logText_ = new QPlainTextEdit(dock);
    logText_->setReadOnly(true);
    logText_->setMaximumBlockCount(2000);
    dock->setWidget(logText_);
    dock->setMinimumHeight(130);
    addDockWidget(Qt::BottomDockWidgetArea, dock);
}

void VisionStudioWindow::buildWorkspace()
{
    QSplitter *verticalSplitter = new QSplitter(Qt::Vertical, this);

    workflowScene_ = new QGraphicsScene(this);
    workflowScene_->setSceneRect(0, 0, 1800, 1000);
    workflowScene_->setBackgroundBrush(QColor(31, 37, 46));

    workflowView_ = new QGraphicsView(workflowScene_, verticalSplitter);
    workflowView_->setRenderHint(QPainter::Antialiasing);
    workflowView_->setDragMode(QGraphicsView::RubberBandDrag);
    workflowView_->setBackgroundBrush(QColor(31, 37, 46));
    verticalSplitter->addWidget(workflowView_);

    QWidget *imagePanel = new QWidget(verticalSplitter);
    QHBoxLayout *imageLayout = new QHBoxLayout(imagePanel);
    imageLayout->setContentsMargins(6, 6, 6, 6);

    QVBoxLayout *originalLayout = new QVBoxLayout;
    QLabel *originalTitle = new QLabel(QStringLiteral("原始图像"));
    originalTitle->setObjectName(QStringLiteral("ImageTitle"));
    originalView_ = new QLabel(QStringLiteral("请打开一张图像"));
    originalView_->setAlignment(Qt::AlignCenter);
    originalView_->setMinimumSize(300, 180);
    originalView_->setStyleSheet(QStringLiteral(
        "QLabel { background:#20252d; color:#cbd5e1; border:1px solid #465160; }"));
    originalLayout->addWidget(originalTitle);
    originalLayout->addWidget(originalView_);

    QVBoxLayout *processedLayout = new QVBoxLayout;
    QLabel *processedTitle = new QLabel(QStringLiteral("处理结果"));
    processedTitle->setObjectName(QStringLiteral("ImageTitle"));
    processedView_ = new QLabel(QStringLiteral("等待处理"));
    processedView_->setAlignment(Qt::AlignCenter);
    processedView_->setMinimumSize(300, 180);
    processedView_->setStyleSheet(QStringLiteral(
        "QLabel { background:#20252d; color:#cbd5e1; border:1px solid #465160; }"));
    processedLayout->addWidget(processedTitle);
    processedLayout->addWidget(processedView_);

    imageLayout->addLayout(originalLayout);
    imageLayout->addLayout(processedLayout);
    verticalSplitter->addWidget(imagePanel);
    verticalSplitter->setStretchFactor(0, 3);
    verticalSplitter->setStretchFactor(1, 2);

    setCentralWidget(verticalSplitter);

    setStyleSheet(QStringLiteral(
        "QMainWindow { background:#eef1f5; }"
        "QDockWidget::title { background:#344256; color:white; padding:7px; }"
        "QListWidget { background:#f8fafc; }"
        "QListWidget::item { padding:7px; border-bottom:1px solid #e2e8f0; }"
        "QListWidget::item:selected { background:#dbeafe; color:#1d4ed8; }"
        "QTreeWidget { background:#f8fafc; }"
        "QPlainTextEdit { background:#17212b; color:#d5e2ef; }"
        "QToolBar { spacing:6px; padding:4px; }"
        "QToolButton { padding:5px 10px; }"
    ));
}

void VisionStudioWindow::openImage()
{
    const QString fileName = QFileDialog::getOpenFileName(
        this, QStringLiteral("打开图像"), QString(),
        QStringLiteral("图像文件 (*.png *.jpg *.jpeg *.bmp *.tif *.tiff)"));
    if (fileName.isEmpty()) return;

    const QByteArray path = QFile::encodeName(fileName);
    cv::Mat image = cv::imread(path.constData(), cv::IMREAD_COLOR);
    if (image.empty()) {
        QMessageBox::warning(this, QStringLiteral("读取失败"),
                             QStringLiteral("无法读取所选图像。"));
        appendLog(QStringLiteral("图像读取失败：%1").arg(fileName));
        return;
    }

    originalImage_ = image.clone();
    currentImage_ = image.clone();
    currentImagePath_ = fileName;
    updateImageViews();
    appendLog(QStringLiteral("已加载图像：%1 (%2 x %3)")
              .arg(QFileInfo(fileName).fileName())
              .arg(image.cols).arg(image.rows));
    statusBar()->showMessage(QStringLiteral("图像已加载"));
}

void VisionStudioWindow::saveImage()
{
    if (!ensureImage()) return;
    QString fileName = QFileDialog::getSaveFileName(
        this, QStringLiteral("保存处理结果"), QStringLiteral("result.png"),
        QStringLiteral("PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)"));
    if (fileName.isEmpty()) return;

    const QByteArray path = QFile::encodeName(fileName);
    if (!cv::imwrite(path.constData(), currentImage_)) {
        QMessageBox::warning(this, QStringLiteral("保存失败"),
                             QStringLiteral("保存图像失败，请检查文件路径。"));
        return;
    }
    appendLog(QStringLiteral("处理结果已保存：%1").arg(fileName));
}

void VisionStudioWindow::restoreImage()
{
    if (originalImage_.empty()) {
        appendLog(QStringLiteral("没有可恢复的原始图像。"));
        return;
    }
    currentImage_ = originalImage_.clone();
    updateImageViews();
    appendLog(QStringLiteral("已恢复原始图像。"));
}

void VisionStudioWindow::addSelectedTool()
{
    if (!toolList_->currentItem()) {
        QMessageBox::information(this, QStringLiteral("提示"),
                                 QStringLiteral("请先在左侧工具箱中选择一个工具。"));
        return;
    }
    addWorkflowNode(toolList_->currentItem()->text());
}

void VisionStudioWindow::runSelectedTool()
{
    if (!toolList_->currentItem()) {
        QMessageBox::information(this, QStringLiteral("提示"),
                                 QStringLiteral("请先选择一个工具。"));
        return;
    }
    executeTool(toolList_->currentItem()->text());
}

void VisionStudioWindow::onToolSelected()
{
    if (!toolList_->currentItem()) return;
    const QString name = toolList_->currentItem()->text();
    propertyTree_->clear();
    auto *root = new QTreeWidgetItem(propertyTree_,
        {QStringLiteral("工具名称"), name});
    new QTreeWidgetItem(root, {QStringLiteral("操作方式"), QStringLiteral("双击添加节点并执行")});
    new QTreeWidgetItem(root, {QStringLiteral("图像输入"), QStringLiteral("当前处理图像")});
    root->setExpanded(true);
}

void VisionStudioWindow::addWorkflowNode(const QString &name)
{
    auto *node = workflowScene_->addRect(
        QRectF(0, 0, 180, 66),
        QPen(QColor(75, 145, 210), 2),
        QBrush(QColor(49, 68, 91)));
    node->setFlags(QGraphicsItem::ItemIsMovable |
                   QGraphicsItem::ItemIsSelectable |
                   QGraphicsItem::ItemSendsGeometryChanges);
    node->setPos(70 + (nodeCounter_ % 4) * 230,
                 60 + (nodeCounter_ / 4) * 130);

    auto *label = workflowScene_->addText(
        QStringLiteral("%1\n%2").arg(nodeCounter_ + 1).arg(name));
    label->setDefaultTextColor(Qt::white);
    QFont font;
    font.setPointSize(10);
    font.setBold(true);
    label->setFont(font);
    label->setParentItem(node);
    label->setPos(12, 10);

    ++nodeCounter_;
    appendLog(QStringLiteral("已添加流程节点：%1").arg(name));
}

bool VisionStudioWindow::ensureImage() const
{
    if (!currentImage_.empty()) return true;
    QMessageBox::information(const_cast<VisionStudioWindow *>(this),
                             QStringLiteral("提示"),
                             QStringLiteral("请先打开一张图像。"));
    return false;
}

QImage VisionStudioWindow::matToQImage(const cv::Mat &mat) const
{
    if (mat.empty()) return QImage();

    if (mat.channels() == 1) {
        return QImage(mat.data, mat.cols, mat.rows,
                      static_cast<int>(mat.step),
                      QImage::Format_Grayscale8).copy();
    }

    cv::Mat rgb;
    if (mat.channels() == 3)
        cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
    else if (mat.channels() == 4)
        cv::cvtColor(mat, rgb, cv::COLOR_BGRA2RGBA);
    else
        return QImage();

    const QImage::Format format = mat.channels() == 4
        ? QImage::Format_RGBA8888 : QImage::Format_RGB888;
    return QImage(rgb.data, rgb.cols, rgb.rows,
                  static_cast<int>(rgb.step), format).copy();
}

void VisionStudioWindow::updateImageViews()
{
    if (!originalImage_.empty()) {
        originalView_->setPixmap(QPixmap::fromImage(matToQImage(originalImage_))
            .scaled(originalView_->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    if (!currentImage_.empty()) {
        processedView_->setPixmap(QPixmap::fromImage(matToQImage(currentImage_))
            .scaled(processedView_->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

void VisionStudioWindow::executeTool(const QString &name)
{
    if (name == QStringLiteral("图像读取")) {
        openImage();
        return;
    }
    if (name == QStringLiteral("恢复原图")) {
        restoreImage();
        return;
    }
    if (!ensureImage()) return;

    cv::Mat gray;
    if (currentImage_.channels() == 1)
        gray = currentImage_;
    else
        cv::cvtColor(currentImage_, gray, cv::COLOR_BGR2GRAY);

    if (name == QStringLiteral("灰度处理")) {
        currentImage_ = gray.clone();
    } else if (name == QStringLiteral("高斯滤波")) {
        cv::GaussianBlur(currentImage_, currentImage_, cv::Size(5, 5), 0);
    } else if (name == QStringLiteral("中值滤波")) {
        cv::medianBlur(currentImage_, currentImage_, 5);
    } else if (name == QStringLiteral("双边滤波")) {
        cv::bilateralFilter(currentImage_, currentImage_, 9, 75, 75);
    } else if (name == QStringLiteral("阈值分割")) {
        cv::threshold(gray, currentImage_, 127, 255, cv::THRESH_BINARY);
    } else if (name == QStringLiteral("反向阈值")) {
        cv::threshold(gray, currentImage_, 127, 255, cv::THRESH_BINARY_INV);
    } else if (name == QStringLiteral("Canny边缘检测")) {
        cv::Canny(gray, currentImage_, 50, 150);
    } else if (name == QStringLiteral("膨胀")) {
        cv::dilate(currentImage_, currentImage_,
                   cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3)));
    } else if (name == QStringLiteral("腐蚀")) {
        cv::erode(currentImage_, currentImage_,
                  cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3)));
    } else if (name == QStringLiteral("开运算")) {
        cv::morphologyEx(currentImage_, currentImage_, cv::MORPH_OPEN,
                         cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3)));
    } else if (name == QStringLiteral("闭运算")) {
        cv::morphologyEx(currentImage_, currentImage_, cv::MORPH_CLOSE,
                         cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3)));
    } else if (name == QStringLiteral("轮廓检测")) {
        cv::Mat binary;
        cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        cv::Mat result;
        cv::cvtColor(gray, result, cv::COLOR_GRAY2BGR);
        cv::drawContours(result, contours, -1, cv::Scalar(0, 0, 255), 2);
        currentImage_ = result;
        appendLog(QStringLiteral("检测到 %1 个外轮廓。").arg(contours.size()));
    } else {
        appendLog(QStringLiteral("暂不支持该工具：%1").arg(name));
        return;
    }

    updateImageViews();
    appendLog(QStringLiteral("工具执行完成：%1").arg(name));
    statusBar()->showMessage(QStringLiteral("已执行：%1").arg(name), 3000);
}

void VisionStudioWindow::appendLog(const QString &message)
{
    if (!logText_) return;
    const QString time = QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss"));
    logText_->appendPlainText(QStringLiteral("[%1] %2").arg(time, message));
}
