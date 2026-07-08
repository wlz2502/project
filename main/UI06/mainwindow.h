#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QTimer>
#include <QProcess>
#include "camera01.h"
#include "car_control.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateSensorData();
    void onSensorDataRead(int exitCode, QProcess::ExitStatus exitStatus);
    void updateVideo();
    void onTurnOnClicked();
    void onClearClicked();
    void startAIInference();
    void onAIInferenceFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void stopInspection();

private:
    // 新增：暂停/恢复摄像头
    void pauseCamera();
    void resumeCamera();

    Ui::MainWindow *ui;
    QProcess *process;
    Camera01 *camera;
    QTimer *videoTimer;
    MecanumCar *car;
    QTimer *aiTimer;
    QProcess *aiProcess;
    QTimer *stopTimer;
    int totalPlants;
    int totalHealthy;
    int inferenceCount;
    const int MAX_INFERENCES = 5;

    bool isAIPaused;  // 新增：AI推理暂停标志
};

#endif // MAINWINDOW_H
