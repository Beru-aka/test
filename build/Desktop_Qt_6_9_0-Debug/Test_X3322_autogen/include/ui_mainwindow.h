/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QPushButton *btnConnecter;
    QPushButton *btnRelay1On;
    QPushButton *btnRelay1Off;
    QPushButton *btnRelay2On;
    QPushButton *btnRelay2Off;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        btnConnecter = new QPushButton(centralwidget);
        btnConnecter->setObjectName("btnConnecter");
        btnConnecter->setGeometry(QRect(10, 20, 171, 25));
        btnRelay1On = new QPushButton(centralwidget);
        btnRelay1On->setObjectName("btnRelay1On");
        btnRelay1On->setGeometry(QRect(210, 60, 161, 25));
        btnRelay1Off = new QPushButton(centralwidget);
        btnRelay1Off->setObjectName("btnRelay1Off");
        btnRelay1Off->setGeometry(QRect(210, 100, 161, 25));
        btnRelay2On = new QPushButton(centralwidget);
        btnRelay2On->setObjectName("btnRelay2On");
        btnRelay2On->setGeometry(QRect(210, 160, 161, 25));
        btnRelay2Off = new QPushButton(centralwidget);
        btnRelay2Off->setObjectName("btnRelay2Off");
        btnRelay2Off->setGeometry(QRect(210, 200, 161, 25));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnConnecter->setText(QCoreApplication::translate("MainWindow", "Se connecter au X_332", nullptr));
        btnRelay1On->setText(QCoreApplication::translate("MainWindow", "Allumer le relais n\302\2601", nullptr));
        btnRelay1Off->setText(QCoreApplication::translate("MainWindow", "Eteindre le relais n\302\2601", nullptr));
        btnRelay2On->setText(QCoreApplication::translate("MainWindow", "Eteindre le relais n\302\2602", nullptr));
        btnRelay2Off->setText(QCoreApplication::translate("MainWindow", "Allumer le relais n\302\2602", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
