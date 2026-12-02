#include "CameraWorker.h"

CameraWorker::CameraWorker(QObject* parent)
    : QObject(parent)
{
    timer = new QTimer(this);

    timer = nullptr;

    connect(timer, &QTimer::timeout, this, &CameraWorker::readFrame);
}

CameraWorker::~CameraWorker()
{
    timer->stop();

    if (cap.isOpened())
    {
        cap.release();
    }
}

void CameraWorker::startCamera()
{
    if (!cap.open(0))
    {
        emit cameraError("ÉãÏñÍ·´ò¿ªÊ§°Ü£¡");
        return;
    }

    timer = new QTimer(this);

    connect(timer, &QTimer::timeout,
        this, &CameraWorker::readFrame);

    timer->start(10);
}

void CameraWorker::readFrame()
{
    cv::Mat frame;

    if (!cap.read(frame) || frame.empty())
    {
        return;
    }

    cv::Mat grayImage;

    cv::cvtColor(
        frame,
        grayImage,
        cv::COLOR_BGR2GRAY
    );

    QImage original = matToQImage(frame);
    QImage processed = matToQImage(grayImage);

    emit frameReady(original, processed);
}

void CameraWorker::stopCamera()
{
    if (timer)
    {
        timer->stop();
        timer->deleteLater();
        timer = nullptr;
    }

    if (cap.isOpened())
    {
        cap.release();
    }
}

static QImage matToQImage(const cv::Mat& mat)
{
    if (mat.empty())
        return QImage();

    if (mat.channels() == 3)
    {
        cv::Mat rgbImage;

        cv::cvtColor(
            mat,
            rgbImage,
            cv::COLOR_BGR2RGB
        );

        return QImage(
            rgbImage.data,
            rgbImage.cols,
            rgbImage.rows,
            rgbImage.step,
            QImage::Format_RGB888
        ).copy();
    }
    else if (mat.channels() == 1)
    {
        return QImage(
            mat.data,
            mat.cols,
            mat.rows,
            mat.step,
            QImage::Format_Grayscale8
        ).copy();
    }

    return QImage();
}