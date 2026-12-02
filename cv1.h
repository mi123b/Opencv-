#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_cv1.h"
#include <opencv2/opencv.hpp>
#include<QStringList>
#include <QListWidgetItem>
#include <QThread>
#include "CameraWorker.h"

class cv1 : public QMainWindow
{
    Q_OBJECT

public:
    cv1(QWidget *parent = nullptr);
    ~cv1();

public slots:
    void openImage();
    void grayImage();
    void fristImage();
    void twoImage();
    void two_Image();
    void thresholdImage(int value);
    void gaussianImage();
    void medianImage();
    void bilateralImage();
    void cannyImage();
    void cannySliderImage();
    void saveImage();
    void dilateImage();
    void erodeImage();
    void openingImage();
    void closingImage();
    void contoursImage();
    void importImageFolder();
    void onImageItemClicked(QListWidgetItem* item);
    void testCamera();
    void updateCameraImage(QImage original,QImage processed);
private:
    Ui::cv1Class ui;
    cv::Mat originalImage;
    cv::Mat currentImage;
    cv::Mat resultImage;
    void displayImage(const cv::Mat& image);
    QStringList imagePaths;
    //摄像头工作线程
    QThread* cameraThread = nullptr;
    //摄像头采集的对象
    CameraWorker* cameraWorker = nullptr;
protected:
    void resizeEvent(QResizeEvent* event)override;

};