#include "cv1.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QImage>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <QResizeEvent>
#include <QSlider>
#include <QFileInfo>
#include<QDebug>
#include<string>
#include <QDir>
//信号槽
cv1::cv1(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    cameraThread = new QThread(this);

    cameraWorker = new CameraWorker();

    cameraWorker->moveToThread(cameraThread);

    cameraThread->start();

    connect(cameraThread,&QThread::started,cameraWorker,&CameraWorker::startCamera);

    //connect(ui.openButton, &QPushButton::clicked, this, &cv1::openImage);
    connect(ui.actionopenimage, &QAction::triggered, this, &cv1::openImage);
    //反人类设计
    //connect(ui.openimagemenu, &QMenu::customContextMenuRequested, this, &cv1::openImage);
    //ui.openimagemenu->setContextMenuPolicy(Qt::CustomContextMenu);

    //connect(ui.btnGray, &QPushButton::clicked, this, &cv1::grayImage);
    connect(ui.actiongray, &QAction::triggered, this, &cv1::grayImage);

    //connect(ui.fristbtn, &QPushButton::clicked, this, &cv1::fristImage);
    connect(ui.actionrestore, &QAction::triggered, this, &cv1::fristImage);

    //connect(ui.btntwo, &QPushButton::clicked, this, &cv1::twoImage);
    connect(ui.actiontwo, &QAction::triggered, this, &cv1::twoImage);

    //connect(ui.btn_two, &QPushButton::clicked, this, &cv1::two_Image);
    connect(ui.action_two, &QAction::triggered, this, &cv1::two_Image);

    connect(ui.twoSlider, &QSlider::valueChanged, this, &cv1::thresholdImage);
    
    //connect(ui.gaussianbtn, &QPushButton::clicked, this, &cv1::gaussianImage);
    connect(ui.actiongaussian, &QAction::triggered, this, &cv1::gaussianImage);

    //connect(ui.medianbtn, &QPushButton::clicked, this, &cv1::medianImage);
    connect(ui.actionmedian, &QAction::triggered, this, &cv1::medianImage);

    //connect(ui.bilateralbtn, &QPushButton::clicked, this, &cv1::bilateralImage);
    connect(ui.actionbilateral, &QAction::triggered, this, &cv1::bilateralImage);

    //connect(ui.cannybtn, &QPushButton::clicked, this, &cv1::cannyImage);
    connect(ui.actioncanny,&QAction::triggered,this ,&cv1::cannyImage);

    //false则关闭Slider的实时处理
    //ui.cannymaxSlider->setTracking(false);
    //ui.cannyminSlider->setTracking(false);

    connect(ui.cannymaxSlider, &QSlider::valueChanged, this, &cv1::cannySliderImage);
    connect(ui.cannyminSlider, &QSlider::valueChanged, this, &cv1::cannySliderImage);

    //connect(ui.savebtn, &QPushButton::clicked, this, &cv1::saveImage);
    connect(ui.actionsaveimage, &QAction::triggered, this, &cv1::saveImage);

    //connect(ui.medianbtn, &QPushButton::clicked, this, &cv1::medianImage);
    connect(ui.actionmedian, &QAction::triggered, this, &cv1::medianImage);

    //connect(ui.erodebtn, &QPushButton::clicked, this, &cv1::erodeImage);
    connect(ui.actionerode, &QAction::triggered, this, &cv1::erodeImage);

    //connect(ui.dilatebtn, &QPushButton::clicked, this, &cv1::dilateImage);
    connect(ui.actiondilate, &QAction::triggered, this, &cv1::dilateImage);

    //connect(ui.openingbtn, &QPushButton::clicked, this, &cv1::openingImage);
    connect(ui.actionopening, &QAction::triggered, this, &cv1::openingImage);

    //connect(ui.closingbtn, &QPushButton::clicked, this, &cv1::closingImage);
    connect(ui.actionclosing, &QAction::triggered, this, &cv1::closingImage);

    //connect(ui.contoursbtn, &QPushButton::clicked, this, &cv1::contoursImage);
    connect(ui.actioncontours, &QAction::triggered, this, &cv1::contoursImage);

    //connect(ui.importFoldeerbtn, &QPushButton::clicked, this, &cv1::importImageFolder);
    connect(ui.actionimportimage, &QAction::triggered, this, &cv1::importImageFolder);

    connect(ui.imageListwidget, &QListWidget::itemClicked, this, &cv1::onImageItemClicked);

    connect(ui.actiontestcamera, &QAction::triggered, this, &cv1::testCamera);

}

cv1::~cv1()
{}
//打开图片
void cv1::openImage()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        u8"选择图片",
        "",
        "Images(*.png *.jpg *.jpeg *.bmp)"
    );

    if (fileName.isEmpty()) {
        return;
    }

    cv::Mat image = cv::imread(
        fileName.toLocal8Bit().constData()
    );

    if (image.empty()) {
        QMessageBox::warning(this, u8"错误", u8"图片读取失败!");
        return;
    }

    originalImage = image.clone();
    currentImage = originalImage.clone();
    displayImage(currentImage);

    QImage origimage;
    cv::Mat rgbimage;
    cv::cvtColor(
        originalImage,
        rgbimage,
        cv::COLOR_BGR2RGB
    );
    origimage = QImage(
        rgbimage.data,
        rgbimage.cols,
        rgbimage.rows,
        rgbimage.step,
        QImage::Format_BGR888
    ).copy();

    QPixmap Pixmap = QPixmap::fromImage(origimage);
    ui.orgiimage->setPixmap(
        Pixmap.scaled(
            ui.orgiimage->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        )
    );
}
//打开文件夹
void cv1::importImageFolder() {
    QString foloderPath = QFileDialog::getExistingDirectory(
        this,
        u8"选择文件夹",
        ""
    );
    
    if (foloderPath.isEmpty()) {
        return;
    }

    QDir dir(foloderPath);

    QStringList filters;
    filters << "*.jpg"
        << "*.jpeg"
        << "*.png"
        << "*.bmp";

    QStringList imageFiles = dir.entryList(
        filters,
        QDir::Files,
        QDir::Name
    );

    imagePaths.clear();

    ui.imageListwidget->clear();

    for (const QString& fileName : imageFiles)
    {
        QString fullPath = dir.absoluteFilePath(fileName);

        imagePaths.append(fullPath);

        ui.imageListwidget->addItem(fileName);
    }
}
//文件夹选择图片
void cv1::onImageItemClicked(QListWidgetItem* item)
{
    int index = ui.imageListwidget->row(item);

    if (index < 0 || index >= imagePaths.size()) {
        return;
    }

    QString filePath = imagePaths[index];

    originalImage = cv::imread(
        filePath.toLocal8Bit().constData()
    );

    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"提示", u8"图片读取失败！");
        return;
    }

    currentImage = originalImage.clone();

    displayImage(currentImage);
    QImage origimage;
    cv::Mat rgbimage;
    cv::cvtColor(
        originalImage,
        rgbimage,
        cv::COLOR_BGR2RGB
    );
    origimage = QImage(
        rgbimage.data,
        rgbimage.cols,
        rgbimage.rows,
        rgbimage.step,
        QImage::Format_BGR888
    ).copy();

    QPixmap Pixmap = QPixmap::fromImage(origimage);
    ui.orgiimage->setPixmap(
        Pixmap.scaled(
            ui.orgiimage->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        )
    );
}
//显示图片
void cv1::displayImage(const cv::Mat& image) {
    if (image.empty()) {
        return;
    }

    QImage qImage;

    if (image.channels() == 3) {
        cv::Mat rgbImage;

        cv::cvtColor(
            image,
            rgbImage,
            cv::COLOR_BGR2RGB
        );
        qImage = QImage(
            rgbImage.data,
            rgbImage.cols,
            rgbImage.rows,
            rgbImage.step,
            QImage::Format_RGB888
        ).copy();
    }
    else if (image.channels() == 1) {
        qImage = QImage(
            image.data,
            image.cols,
            image.rows,
            image.step,
            QImage::Format_Grayscale8
        ).copy();
    }

    QPixmap pixmap = QPixmap::fromImage(qImage);
    ui.image->setPixmap(
        pixmap.scaled(
            ui.image->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        )
    );
}
void cv1::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    displayImage(currentImage);
}
//灰度化
void cv1::grayImage()
{
    if (originalImage.empty())
    {
        QMessageBox::warning(this, u8"提示", u8"请先打开图片！");
        return;
    }

    cv::cvtColor(
        originalImage,
        currentImage,
        cv::COLOR_BGR2GRAY
    );

    displayImage(currentImage);
}
//初始图片
void cv1::fristImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵",u8"先打开图片");
        return;
    }

    currentImage = originalImage.clone();
    displayImage(currentImage);
}
//二值化，阈值127
void cv1::twoImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵",u8"先打开图片");
        return;
    }

    cv::Mat grayImage;
    cv::Mat twoImage;

    if (currentImage.channels() == 3) {
        cv::cvtColor(currentImage, grayImage, cv::COLOR_BGR2GRAY);
    }
    else
    {
        grayImage = currentImage.clone();
    }

    cv::threshold(grayImage, twoImage, 127, 255, cv::THRESH_BINARY);
    currentImage = twoImage.clone();
    displayImage(currentImage);
}
//反向二值化
void cv1::two_Image() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵",u8"先打开图片");
        return;
    }

    cv::Mat grayImage;
    cv::Mat twoImage;

    if (currentImage.channels() == 3) {
        cv::cvtColor(currentImage, grayImage, cv::COLOR_BGR2GRAY);
    }
    else
    {
        grayImage = currentImage.clone();
    }

    cv::threshold(grayImage, twoImage, 127, 255, cv::THRESH_BINARY_INV);
    currentImage = twoImage.clone();
    displayImage(currentImage);
}
//滑动条二值化
void cv1::thresholdImage(int value)
{
    if (originalImage.empty())
    {
        return;
    }

    cv::Mat grayImage;
    cv::Mat binaryImage;

    // 先将原图转换为灰度图
    if (originalImage.channels() == 3)
    {
        cv::cvtColor(originalImage, grayImage,
            cv::COLOR_BGR2GRAY);
    }
    else
    {
        grayImage = originalImage.clone();
    }

    // 使用滑动条的数值作为二值化阈值
    cv::threshold(grayImage, binaryImage,
        value, 255, cv::THRESH_BINARY);

    currentImage = binaryImage.clone();

    displayImage(currentImage);

    // 更新阈值显示标签
    ui.valueLabel->setText(
        QString(u8"当前阈值：%1").arg(value)
    );
}

//高斯模糊
void cv1::gaussianImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"先打开图片");
        return;
    }

    cv::GaussianBlur(originalImage, resultImage, cv::Size(3, 3), 0);
    currentImage = resultImage.clone();
    displayImage(currentImage);
}

//中值滤波
void cv1::medianImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"先打开图片");
        return;
    }

    cv::medianBlur(originalImage, resultImage, 3);
    currentImage = resultImage.clone();
    displayImage(currentImage);
}

//双边滤波
void cv1::bilateralImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"先打开图片");
        return;
    }

    cv::bilateralFilter(originalImage, resultImage, 9, 75, 75);
    currentImage = resultImage.clone();
    displayImage(currentImage);
}

//canny边缘检测
void cv1::cannyImage() {

    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"先打开图片");
        return;
    }

    cv::Mat grayImage;

    if (originalImage.channels() == 3) {
        cv::cvtColor(originalImage, grayImage, cv::COLOR_BGR2GRAY);
    }
    else
    {
        grayImage = originalImage.clone();
    }

    cv::Canny(grayImage, resultImage, 50, 150);
    currentImage = resultImage.clone();
    displayImage(currentImage);
}

//canny滑动条
void cv1::cannySliderImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"先打开图片");
        return;
    }

    cv::Mat grayImage;

    if (originalImage.channels() == 3) {
        cv::cvtColor(originalImage, grayImage, cv::COLOR_BGR2GRAY);
    }
    else
    {
        grayImage = originalImage.clone();
    }

    int maxThreshold = ui.cannymaxSlider->value();
    int minThreshold = ui.cannyminSlider->value();

    if (minThreshold > maxThreshold) {
        std::swap(minThreshold, maxThreshold);
    }
    ui.cannymaxLabel->setText(
        QString(u8"canny最高阈值:%1").arg(maxThreshold)
    );
    ui.cannyminLabel->setText(
        QString(u8"canny最低阈值:%1").arg(minThreshold)
    );

    cv::Canny(grayImage, resultImage, minThreshold, maxThreshold);
    currentImage = resultImage.clone();
    displayImage(currentImage);
}
//保存图片
void cv1::saveImage() {

    if (currentImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"当前没有可保存的图像");
        return;
    }

    QString selectedFilter;
    QString fileName = QFileDialog::getSaveFileName(
        this,
        u8"保存图像",
        "",
        u8"PNG(*.png);;JPG(*.jpg);;BMP(*.bmp)",
        &selectedFilter
    );

    // 判断用户是否取消保存
    if (fileName.isEmpty()) {
        return;
    }

    // 如果用户没有输入扩展名，就自动补全
    if (QFileInfo(fileName).suffix().isEmpty()) {

        if (selectedFilter.startsWith("PNG")) {
            fileName += ".png";
        }
        else if (selectedFilter.startsWith("JPG")) {
            fileName += ".jpg";
        }
        else if (selectedFilter.startsWith("BMP")) {
            fileName += ".bmp";
        }
    }

    if (cv::imwrite(fileName.toLocal8Bit().toStdString(), currentImage)) {
        QMessageBox::warning(this, u8"喵",u8"保存成功");
    }
    else
    {
        QMessageBox::warning(this, u8"喵",u8"保存失败");
    }
}

//图像腐蚀

void cv1::erodeImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"先打开图片");
        return;
    }

    cv::Mat kernel = cv::getStructuringElement(
        cv::MORPH_RECT,
        cv::Size(3,3)
    );
    cv::Mat result;
    cv::erode(currentImage, result, kernel);
    currentImage = result.clone();
    displayImage(currentImage);
}

//图像膨胀
void cv1::dilateImage() {
    if (originalImage.empty()) {
        QMessageBox::warning(this, u8"喵", u8"先打开图片");
        return;
    }

    cv::Mat kernel = cv::getStructuringElement(
        cv::MORPH_RECT,
        cv::Size(3, 3)
    );
    cv::Mat result;
    cv::dilate(currentImage, result, kernel);
    currentImage = result.clone();
    displayImage(currentImage);
}
//开运算
void cv1::openingImage() {
    if (originalImage.empty())
    {
        QMessageBox::warning(this, u8"提示", u8"请先打开图片！");
        return;
    }

    cv::Mat kernel = cv::getStructuringElement(
        cv::MORPH_RECT,
        cv::Size(3, 3)
    );
    cv::Mat result;
    cv::morphologyEx(currentImage, result, cv::MORPH_OPEN, kernel);
    currentImage = result.clone();
    displayImage(currentImage);
}
//闭运算
void cv1::closingImage() {
    if (originalImage.empty())
    {
        QMessageBox::warning(this, u8"提示", u8"请先打开图片！");
        return;
    }

    cv::Mat kernel = cv::getStructuringElement(
        cv::MORPH_RECT,
        cv::Size(3, 3)
    );
    cv::Mat result;
    cv::morphologyEx(currentImage, result, cv::MORPH_CLOSE, kernel);
    currentImage = result.clone();
    displayImage(currentImage);
}
//轮廓检测
void cv1::contoursImage() {
    if (originalImage.empty())
    {
        QMessageBox::warning(this, u8"提示", u8"请先打开图片！");
        return;
    }

    cv::Mat grayImage;
    cv::cvtColor(currentImage, grayImage, cv::COLOR_BGR2GRAY);
    cv::Mat binaryImage;
    //这里cv::THRESH_OTSU是让cv自动计算一个比较合适的二值化阈值,可通过thresholdValue来查看值是多少
    cv::threshold(grayImage, binaryImage, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);

    std::vector<std::vector<cv::Point>>contours;
    std::vector<cv::Vec4i>hierarchy;

    cv::findContours(
        binaryImage,
        contours,
        hierarchy,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    cv::Mat result;
    cv::cvtColor(binaryImage, result, cv::COLOR_GRAY2BGR);

    /*cv::drawContours(
        result,//绘制的图片
        contours,//轮廓
        -1,//全部绘制：0：只绘制第一个，1：只绘制第二个，如此递推
        cv::Scalar(0, 0, 255),//BGR
        1//线宽
    );
    */
    for (int i = 0; i < contours.size(); i++)
    {
        //计算面积
        double area = cv::contourArea(contours[i]);
        //计算周长
        double perimeter = cv::arcLength(contours[i], true);
        qDebug() << u8"第" << i + 1 << u8"个轮廓";
        qDebug() << u8"面积：" << area;
        qDebug() << u8"周长：" << perimeter;
    }
/*
    for (int i = 0; i < contours.size(); i++) {
        cv::Rect rect = cv::boundingRect(contours[i]);

        cv::rectangle(
            result,
            rect,
            cv::Scalar(0, 200, 0),
            1
        );
    }
*/
    for (int i = 0; i < contours.size(); i++) {
        cv::RotatedRect box = cv::minAreaRect(contours[i]);

        cv::Point2f vertices[4];

        box.points(vertices);

        double area = cv::contourArea(contours[i]);

        std::string text = std::to_string(area);

        if (area < 1000) {
            continue;
        }

        for (int j = 0; j < 4; j++)
        {
            cv::line(result, vertices[j], vertices[(j + 1) % 4], cv::Scalar(0, 0, 255), 3);

            cv::circle(result, vertices[j], 5, cv::Scalar(0, 255, 0), -1);

            cv::putText(result,text,cv::Point(box.center.x,box.center.y),cv::FONT_HERSHEY_SIMPLEX,0.7,cv::Scalar(0,255,0),2);
        }
    }

    currentImage = result.clone();
    displayImage(currentImage);

    QMessageBox::information(
        this,
        u8"轮廓检测",
        QString(u8"检测到%1个轮廓").arg(contours.size())
    );
}
void cv1::testCamera() {
    cv::VideoCapture cap(0);

    if (!cap.isOpened()) {
        QMessageBox::warning(
            this,
            u8"错误",
            u8"摄像头打开失败"
        );
        return;
    }

    cv::Mat frame;

    if (!cap.read(frame) || frame.empty())
    {
        QMessageBox::warning(
            this,
            u8"错误",
            u8"读取摄像头画面失败！"
        );

        cap.release();
        return;
    }

    QMessageBox::information(
        this,
        u8"成功",
        u8"摄像头打开成功，已经读取到一帧图像！"
    );
    originalImage = frame.clone();
    currentImage = originalImage.clone();
    displayImage(currentImage);
    cap.release();
}