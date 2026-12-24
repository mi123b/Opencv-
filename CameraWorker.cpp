#include "CameraWorker.h"

#include <QTimer>
#include <QDebug>

namespace
{
QImage matToQImage(const cv::Mat &mat)
{
    if (mat.empty())
        return QImage();

    if (mat.channels() == 3) {
        cv::Mat rgb;
        cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
        return QImage(rgb.data, rgb.cols, rgb.rows,
                      static_cast<int>(rgb.step),
                      QImage::Format_RGB888).copy();
    }

    if (mat.channels() == 1) {
        return QImage(mat.data, mat.cols, mat.rows,
                      static_cast<int>(mat.step),
                      QImage::Format_Grayscale8).copy();
    }

    return QImage();
}
}

CameraWorker::CameraWorker(QObject *parent)
    : QObject(parent),
      timer_(nullptr)
{
}

CameraWorker::~CameraWorker()
{
    stopCamera();
}

void CameraWorker::startCamera()
{
    if (cap.isOpened())
        return;

    if (!cap.open(0)) {
        emit cameraError(QStringLiteral("摄像头打开失败！"));
        return;
    }

    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, &CameraWorker::readFrame);
    timer_->start(30);

    emit cameraError(QStringLiteral("摄像头已成功启动。"));
}

void CameraWorker::readFrame()
{
    cv::Mat frame;
    if (!cap.read(frame) || frame.empty())
        return;

    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

    emit frameReady(matToQImage(frame), matToQImage(gray));
}

void CameraWorker::stopCamera()
{
    if (timer_) {
        timer_->stop();
        timer_->deleteLater();
        timer_ = nullptr;
    }

    if (cap.isOpened())
        cap.release();
}
