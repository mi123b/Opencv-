#pragma once

#include <QObject>
#include <QImage>
#include <opencv2/opencv.hpp>

class QTimer;

class CameraWorker : public QObject
{
    Q_OBJECT

public:
    explicit CameraWorker(QObject *parent = nullptr);
    ~CameraWorker() override;

signals:
    void frameReady(QImage original, QImage processed);
    void cameraError(QString message);

public slots:
    void startCamera();
    void stopCamera();

private slots:
    void readFrame();

private:
    cv::VideoCapture cap;
    QTimer *timer_;
};
