#pragma once

#include <QObject>
#include <opencv2/opencv.hpp>
#include <QTimer>
#include <QImage>

class CameraWorker : public QObject
{
    Q_OBJECT

public:
    explicit CameraWorker(QObject* parent = nullptr);
    ~CameraWorker();

signals:

    // 摄像头读取到图像后，发送图像
    void frameReady(QImage image);

    // 摄像头打开失败时，发送错误信息
    void cameraError(QString message);

    void frameReady(QImage original,QImage processed);
public slots:

    // 开启摄像头
    void startCamera();

    // 关闭摄像头
    void stopCamera();

private slots:

    // 读取一帧图像
    void readFrame();

private:

    cv::VideoCapture cap;

    QTimer* timer = nullptr;
};