#include "CameraWorker.h"

CameraWorker::CameraWorker(QObject* parent)
    : QObject(parent)
{
    // 创建定时器
    timer = new QTimer(this);
}

CameraWorker::~CameraWorker()
{
    // 确保定时器停止
    timer->stop();

    // 释放摄像头
    if (cap.isOpened())
    {
        cap.release();
    }
}