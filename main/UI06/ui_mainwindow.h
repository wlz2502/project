/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QLabel *label_camera;
    QFrame *frame;
    QLabel *label_temp;
    QLabel *label_humi;
    QLabel *label_light;
    QLabel *label_plantsum;
    QLabel *label_passplant;
    QLabel *label_passrate;
    QPushButton *button_turnon;
    QPushButton *button_exit;
    QLabel *label_title;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1520, 987);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        label_camera = new QLabel(centralWidget);
        label_camera->setObjectName(QString::fromUtf8("label_camera"));
        label_camera->setGeometry(QRect(0, 0, 911, 651));
        label_camera->setStyleSheet(QString::fromUtf8("border: 2px solid #00CCFF;\n"
"background-color: 1a1a2e;"));
        frame = new QFrame(centralWidget);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(910, -10, 181, 661));
        frame->setMaximumSize(QSize(280, 16777215));
        frame->setStyleSheet(QString::fromUtf8("background-color: rgba(0,0,0,200);\n"
"border-radius: 10px;\n"
""));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        label_temp = new QLabel(frame);
        label_temp->setObjectName(QString::fromUtf8("label_temp"));
        label_temp->setGeometry(QRect(10, 40, 171, 20));
        label_temp->setStyleSheet(QString::fromUtf8("color:#00FF00;"));
        label_humi = new QLabel(frame);
        label_humi->setObjectName(QString::fromUtf8("label_humi"));
        label_humi->setGeometry(QRect(10, 70, 171, 17));
        label_humi->setStyleSheet(QString::fromUtf8("color:#00FF00;\344\273\216"));
        label_light = new QLabel(frame);
        label_light->setObjectName(QString::fromUtf8("label_light"));
        label_light->setGeometry(QRect(10, 100, 171, 17));
        label_light->setStyleSheet(QString::fromUtf8("color:#00FF00;"));
        label_plantsum = new QLabel(frame);
        label_plantsum->setObjectName(QString::fromUtf8("label_plantsum"));
        label_plantsum->setGeometry(QRect(10, 130, 171, 17));
        label_plantsum->setStyleSheet(QString::fromUtf8("color:#00FF00;"));
        label_passplant = new QLabel(frame);
        label_passplant->setObjectName(QString::fromUtf8("label_passplant"));
        label_passplant->setGeometry(QRect(10, 160, 171, 17));
        label_passplant->setStyleSheet(QString::fromUtf8("color: #00FF00;\344\273\216"));
        label_passrate = new QLabel(frame);
        label_passrate->setObjectName(QString::fromUtf8("label_passrate"));
        label_passrate->setGeometry(QRect(10, 190, 171, 20));
        label_passrate->setStyleSheet(QString::fromUtf8("color: #00FF00;"));
        button_turnon = new QPushButton(frame);
        button_turnon->setObjectName(QString::fromUtf8("button_turnon"));
        button_turnon->setGeometry(QRect(30, 270, 121, 111));
        button_turnon->setStyleSheet(QString::fromUtf8("background-color: #2196F3;\n"
"color: white;\n"
"font-weight: bold;\n"
"border: none;\n"
"border-radius: 4px;\n"
"padding: 6px;"));
        button_exit = new QPushButton(frame);
        button_exit->setObjectName(QString::fromUtf8("button_exit"));
        button_exit->setGeometry(QRect(28, 410, 121, 51));
        button_exit->setStyleSheet(QString::fromUtf8("background: #F44336;\n"
"color: white;\n"
"font-weight: bold;\n"
"border: none;\n"
"border-radius: 4px;\n"
"padding : 6px;"));
        label_title = new QLabel(centralWidget);
        label_title->setObjectName(QString::fromUtf8("label_title"));
        label_title->setGeometry(QRect(20, 20, 221, 20));
        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1520, 22));
        MainWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label_camera->setText(QCoreApplication::translate("MainWindow", "camera", nullptr));
        label_temp->setText(QCoreApplication::translate("MainWindow", "\346\270\251\345\272\246\357\274\232", nullptr));
        label_humi->setText(QCoreApplication::translate("MainWindow", "\346\271\277\345\272\246\357\274\232", nullptr));
        label_light->setText(QCoreApplication::translate("MainWindow", "\345\205\211\345\274\272\345\272\246\357\274\232", nullptr));
        label_plantsum->setText(QCoreApplication::translate("MainWindow", "\350\247\202\346\265\213\346\244\215\346\240\252\346\225\260\357\274\232", nullptr));
        label_passplant->setText(QCoreApplication::translate("MainWindow", "\345\201\245\345\272\267\346\244\215\346\240\252\346\225\260\357\274\232", nullptr));
        label_passrate->setText(QCoreApplication::translate("MainWindow", "\345\220\210\346\240\274\347\216\207\357\274\232", nullptr));
        button_turnon->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213\345\267\241\346\243\200", nullptr));
        button_exit->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
        label_title->setText(QCoreApplication::translate("MainWindow", "\346\244\215\347\211\251\347\233\221\346\265\213\347\263\273\347\273\237", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
