#include "camera01.h"
#include <QDebug>

Camera01::Camera01(QObject *parent)
    : QObject(parent)
    , frameWidth(640)
    , frameHeight(480)
{
}

Camera01::~Camera01()
{
    release();
}

bool Camera01::init(int width, int height)
{
    frameWidth = width;
    frameHeight = height;

    cap.open(23);

    if (!cap.isOpened()) {
        qDebug() << "无法打开摄像头 /dev/video23";
        return false;
    }

    cap.set(cv::CAP_PROP_FRAME_WIDTH, frameWidth);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, frameHeight);

    qDebug() << "摄像头初始化成功：" << frameWidth << "x" << frameHeight;
    return true;
}

void Camera01::release()
{
    QMutexLocker locker(&mutex);

    if (cap.isOpened()) {
        cap.release();
        qDebug() << "摄像头已释放";
    }
}

QImage Camera01::getFrame()
{
    QMutexLocker locker(&mutex);

    if (!cap.isOpened()) {
        return QImage();
    }

    cv::Mat frame;
    cap >> frame;

    if (frame.empty()) {
        return QImage();
    }

    cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);

    QImage img(frame.data, frame.cols, frame.rows,
               frame.step, QImage::Format_RGB888);

    return img.copy();
}
