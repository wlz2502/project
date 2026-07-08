#ifndef CAMERA01_H
#define CAMERA01_H

#include <QObject>
#include <opencv2/opencv.hpp>
#include <QImage>
#include <QMutex>

class Camera01 : public QObject
{
    Q_OBJECT

public:
    explicit Camera01(QObject *parent = nullptr);
    ~Camera01();

    bool init(int width = 640, int height = 480);
    void release();
    QImage getFrame();
    bool isOpened() const { return cap.isOpened(); }

private:
    cv::VideoCapture cap;
    int frameWidth;
    int frameHeight;
    QMutex mutex;
};

#endif // CAMERA01_H
