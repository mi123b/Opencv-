#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_cv1.h"
#include <opencv2/opencv.hpp>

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
private:
    Ui::cv1Class ui;
    cv::Mat originalImage;
    cv::Mat currentImage;
    cv::Mat resultImage;
    void displayImage(const cv::Mat& image);
protected:
    void resizeEvent(QResizeEvent* event)override;

};

