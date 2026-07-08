#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTimer>
#include <QDebug>
#include <QMessageBox>
#include <QDateTime>
#include <QProcessEnvironment>  // 新增

// ============================================================
// 构造函数
// ============================================================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , process(nullptr)
    , camera(nullptr)
    , videoTimer(nullptr)
    , car(nullptr)
    , aiTimer(nullptr)
    , aiProcess(nullptr)
    , stopTimer(nullptr)
    , totalPlants(0)
    , totalHealthy(0)
    , inferenceCount(0)
    , isAIPaused(false)  // 新增：初始化标志
{
    ui->setupUi(this);
    connect(ui->button_exit, &QPushButton::clicked, this, &MainWindow::close);

    // ---- 1. 传感器定时器（原有） ----
    QTimer *sensorTimer = new QTimer(this);
    connect(sensorTimer, &QTimer::timeout, this, &MainWindow::updateSensorData);
    sensorTimer->start(2000);
    updateSensorData();

    // ---- 2. 摄像头初始化（原有） ----
    camera = new Camera01(this);
    if (camera->init(640, 480)) {
        qDebug() << "摄像头启动成功";
        videoTimer = new QTimer(this);
        connect(videoTimer, &QTimer::timeout, this, &MainWindow::updateVideo);
        videoTimer->start(33);
    } else {
        qDebug() << "摄像头启动失败";
        ui->label_camera->setText("摄像头未连接");
    }

    // ---- 3. 电机初始化（新增） ----
    Motor *fl = new Motor(2, 182, 180);
    Motor *fr = new Motor(1, 174, 172);
    Motor *rl = new Motor(6, 183, 181);
    Motor *rr = new Motor(7, 175, 173);
    car = new MecanumCar(fl, fr, rl, rr, 35.0);

    // ---- 4. 连接按钮（新增） ----
    connect(ui->button_turnon, &QPushButton::clicked,
            this, &MainWindow::onTurnOnClicked);

    // ---- 5. 初始化计数标签 ----
    ui->label_plantsum->setText("植株数: 0");
    ui->label_passplant->setText("健康植株数: 0");
    ui->label_passrate->setText("合格率: 0%");
}

// ============================================================
// 析构函数
// ============================================================
MainWindow::~MainWindow()
{
    if (process && process->state() == QProcess::Running) {
        process->kill();
    }
    if (camera) {
        camera->release();
        delete camera;
        camera = nullptr;
    }
    if (aiProcess && aiProcess->state() == QProcess::Running) {
        aiProcess->kill();
        aiProcess->waitForFinished(1000);
    }
    if (car) {
        delete car;
        car = nullptr;
    }
    delete ui;
}

// ============================================================
// 原有功能：传感器（不变）
// ============================================================
void MainWindow::updateSensorData()
{
    if (process && process->state() == QProcess::Running) {
        return;
    }
    if (process) {
        process->deleteLater();
        process = nullptr;
    }
    process = new QProcess(this);
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &MainWindow::onSensorDataRead);
    process->start("sudo", QStringList() << "python3" << "/root/lastsensor.py");
    QTimer::singleShot(3000, [this]() {
        if (process && process->state() == QProcess::Running) {
            process->kill();
            ui->label_temp->setText("温度: --");
            ui->label_humi->setText("湿度: --");
            ui->label_light->setText("光强: --");
        }
    });
}

void MainWindow::onSensorDataRead(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (exitStatus != QProcess::NormalExit || exitCode != 0) {
        process->deleteLater();
        process = nullptr;
        return;
    }
    QString output = process->readAllStandardOutput().trimmed();
    QStringList parts = output.split(',');
    if (parts.size() == 3) {
        bool ok1, ok2, ok3;
        double temp = parts[0].toDouble(&ok1);
        double humi = parts[1].toDouble(&ok2);
        int light = parts[2].toInt(&ok3);
        if (ok1 && ok2 && ok3) {
            ui->label_temp->setText(QString("温度: %1 摄氏度").arg(temp, 0, 'f', 1));
            ui->label_humi->setText(QString("湿度: %1 %RH").arg(humi, 0, 'f', 1));
            ui->label_light->setText(QString("光强: %1 Lux").arg(light));
        }
    }
    process->deleteLater();
    process = nullptr;
}

// ============================================================
// ★ 修改：摄像头实时画面 - AI推理时暂停
// ============================================================
void MainWindow::updateVideo()
{
    // ====== 新增：如果AI推理中，暂停视频更新 ======
    if (isAIPaused) {
        return;
    }

    if (!camera || !camera->isOpened()) {
        return;
    }
    QImage frame = camera->getFrame();
    if (frame.isNull()) {
        return;
    }
    QPixmap pix = QPixmap::fromImage(frame);
    ui->label_camera->setPixmap(pix.scaled(ui->label_camera->size(),
                                           Qt::KeepAspectRatio,
                                           Qt::SmoothTransformation));
}

// ============================================================
// ★ 新增：暂停摄像头（AI推理前调用）
// ============================================================
void MainWindow::pauseCamera()
{
    if (!isAIPaused) {
        qDebug() << "暂停摄像头，释放资源给AI推理";
        isAIPaused = true;

        // 停止视频定时器
        if (videoTimer) {
            videoTimer->stop();
        }

        // 释放摄像头
        if (camera && camera->isOpened()) {
            camera->release();
        }

        // 显示提示
        ui->label_camera->setText("AI 推理中...");
    }
}

// ============================================================
// ★ 新增：恢复摄像头（AI推理完成后调用）
// ============================================================
void MainWindow::resumeCamera()
{
    if (isAIPaused) {
        qDebug() << "恢复摄像头";
        isAIPaused = false;

        // 重新初始化摄像头
        if (camera && !camera->isOpened()) {
            if (camera->init(640, 480)) {
                qDebug() << "摄像头重新初始化成功";
            } else {
                qDebug() << "摄像头重新初始化失败";
                ui->label_camera->setText("摄像头连接失败");
                return;
            }
        }

        // 重启视频定时器
        if (videoTimer) {
            videoTimer->start(33);
        }
    }
}

// ============================================================
// ★ 新增：启动巡检
// ============================================================
void MainWindow::onTurnOnClicked()
{
    ui->button_turnon->setEnabled(false);

    // 重置计数
    totalPlants = 0;
    totalHealthy = 0;
    inferenceCount = 0;
    ui->label_plantsum->setText("植株数: 0");
    ui->label_passplant->setText("健康植株数: 0");
    ui->label_passrate->setText("合格率: 0%");

    // 1. 启动电机（70% 占空比正转）
    car->startForward(70);

    // 2. 创建 AI 推理定时器（每 8 秒触发一次）
    aiTimer = new QTimer(this);
    connect(aiTimer, &QTimer::timeout, this, &MainWindow::startAIInference);
    aiTimer->start(10000);

    // 3. 立即执行第一次推理（不等 8 秒）
    QTimer::singleShot(100, this, &MainWindow::startAIInference);

    // 4. 设置 45 秒后停止电机
    stopTimer = new QTimer(this);
    stopTimer->setSingleShot(true);
    connect(stopTimer, &QTimer::timeout, this, &MainWindow::stopInspection);
    stopTimer->start(45000);
}

// ============================================================
// ★ 修改：启动一次 AI 推理（推理前暂停摄像头）
// ============================================================
void MainWindow::startAIInference()
{
    // 如果已达到最大推理次数，停止定时器
    if (inferenceCount >= MAX_INFERENCES) {
        if (aiTimer) {
            aiTimer->stop();
        }
        return;
    }

    // 如果上次进程还在运行，跳过本次
    if (aiProcess && aiProcess->state() == QProcess::Running) {
        qDebug() << "上次推理未完成，跳过";
        return;
    }

    // ====== 新增：推理前暂停摄像头 ======
    pauseCamera();

    // 清理旧进程
    if (aiProcess) {
        aiProcess->deleteLater();
        aiProcess = nullptr;
    }

    // 创建新进程执行单次推理脚本
    aiProcess = new QProcess(this);

    // ====== 新增：设置工作目录和环境变量 ======
    aiProcess->setWorkingDirectory("/root");
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PYTHONUNBUFFERED", "1");
    aiProcess->setProcessEnvironment(env);

    // ====== 新增：连接错误输出信号 ======
    connect(aiProcess, &QProcess::readyReadStandardError,
            this, [this]() {
                if (aiProcess) {
                    QString err = aiProcess->readAllStandardError();
                    qDebug() << "AI 错误:" << err.trimmed();
                }
            });

    connect(aiProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &MainWindow::onAIInferenceFinished);

    // 启动脚本（单次推理，输出 PLANT:1 DISEASE:0）
    qDebug() << "启动AI推理，工作目录:" << aiProcess->workingDirectory();
    aiProcess->start("python3", QStringList() << "/root/yolo_infer_once.py");

    // ====== 新增：检查启动状态 ======
    if (!aiProcess->waitForStarted(3000)) {
        qDebug() << "AI进程启动失败";
        resumeCamera();  // 启动失败也要恢复摄像头
        aiProcess->deleteLater();
        aiProcess = nullptr;
        return;
    }

    // 超时处理（10 秒）
    QTimer::singleShot(30000, [this]() {
        if (aiProcess && aiProcess->state() == QProcess::Running) {
            aiProcess->kill();
            qDebug() << "AI 推理超时";
            resumeCamera();  // 超时也要恢复摄像头
        }
    });

    inferenceCount++;  // 已推理次数 +1
    qDebug() << "开始第" << inferenceCount << "次推理";
}

// ============================================================
// ★ 修改：AI 推理完成回调（推理完成后恢复摄像头）
// ============================================================
void MainWindow::onAIInferenceFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    // 读取脚本输出
    QString output = aiProcess->readAllStandardOutput().trimmed();
    QString error = aiProcess->readAllStandardError().trimmed();

    qDebug() << "===== AI 推理完成 =====";
    qDebug() << "退出码:" << exitCode;
    qDebug() << "标准输出:" << output;
    qDebug() << "标准错误:" << error;
    qDebug() << "=====================";

    // 即使退出码非0，如果有输出也尝试解析
    if (exitStatus != QProcess::NormalExit || exitCode != 0) {
        if (output.contains("PLANT:") && output.contains("DISEASE:")) {
            qDebug() << "尽管退出码异常，但输出有效，继续解析";
        } else {
            qDebug() << "AI 推理失败";
            resumeCamera();  // 推理失败也要恢复摄像头
            aiProcess->deleteLater();
            aiProcess = nullptr;
            return;
        }
    }

    // 检查输出是否为空
    if (output.isEmpty()) {
        qDebug() << "输出为空，可能脚本执行失败";
        resumeCamera();
        aiProcess->deleteLater();
        aiProcess = nullptr;
        return;
    }

    // 解析结果（格式：PLANT:1 DISEASE:0）
    int plant = 0, disease = 0;
    QStringList parts = output.split(' ');
    for (const QString &p : parts) {
        if (p.startsWith("PLANT:")) {
            plant = p.mid(6).toInt();
        } else if (p.startsWith("DISEASE:")) {
            disease = p.mid(8).toInt();
        }
    }
    qDebug() << "解析结果: PLANT=" << plant << " DISEASE=" << disease;

    // 更新计数：检测到植物（plant=1）则总植株数 +1
    if (plant == 1 || disease==1) {
        totalPlants++;
        // 无病害（disease=0）则健康植株数 +1
        if (disease == 0) {
            totalHealthy++;
        }
    }

    // 更新 UI 标签
    ui->label_plantsum->setText(QString("植株数: %1").arg(totalPlants));
    ui->label_passplant->setText(QString("健康植株数: %1").arg(totalHealthy));
    double rate = (totalPlants > 0) ? (totalHealthy * 100.0 / totalPlants) : 0.0;
    ui->label_passrate->setText(QString("合格率: %1%").arg(rate, 0, 'f', 1));

    // ====== 新增：推理完成后恢复摄像头 ======
    resumeCamera();

    aiProcess->deleteLater();
    aiProcess = nullptr;
}

// ============================================================
// ★ 修改：停止电机（45 秒后调用）
// ============================================================
void MainWindow::stopInspection()
{
    // 1. 停止电机
    car->stop();

    // 2. 停止 AI 定时器
    if (aiTimer) {
        aiTimer->stop();
        aiTimer->deleteLater();
        aiTimer = nullptr;
    }

    // 3. 如果还有推理进程在运行，强制结束
    if (aiProcess && aiProcess->state() == QProcess::Running) {
        aiProcess->kill();
        aiProcess->deleteLater();
        aiProcess = nullptr;
    }

    // 4. 清理停止定时器
    if (stopTimer) {
        stopTimer->deleteLater();
        stopTimer = nullptr;
    }

    // ====== 新增：恢复摄像头（如果被暂停） ======
    resumeCamera();

    // 5. 更新 UI
    ui->button_turnon->setEnabled(true);
}

// ============================================================
// ★ 新增：重置计数
// ============================================================
void MainWindow::onClearClicked()
{
    totalPlants = 0;
    totalHealthy = 0;
    inferenceCount = 0;
    ui->label_plantsum->setText("植株数: 0");
    ui->label_passplant->setText("健康植株数: 0");
    ui->label_passrate->setText("合格率: 0%");
}
