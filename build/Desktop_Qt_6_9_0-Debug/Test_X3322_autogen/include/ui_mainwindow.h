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
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QPushButton *btnConnecter;
    QLabel *ledInput1;
    QLabel *ledInput2;
    QLabel *ledInput3;
    QLabel *ledInput4;
    QPushButton *btnQuitter;
    QTextEdit *txtLogs;
    QPushButton *btnMarche;
    QPushButton *btnArret;
    QPushButton *btnClearLog;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(636, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        btnConnecter = new QPushButton(centralwidget);
        btnConnecter->setObjectName("btnConnecter");
        btnConnecter->setGeometry(QRect(10, 20, 171, 25));
        ledInput1 = new QLabel(centralwidget);
        ledInput1->setObjectName("ledInput1");
        ledInput1->setGeometry(QRect(20, 340, 91, 17));
        ledInput2 = new QLabel(centralwidget);
        ledInput2->setObjectName("ledInput2");
        ledInput2->setGeometry(QRect(20, 370, 91, 17));
        ledInput3 = new QLabel(centralwidget);
        ledInput3->setObjectName("ledInput3");
        ledInput3->setGeometry(QRect(20, 400, 54, 17));
        ledInput4 = new QLabel(centralwidget);
        ledInput4->setObjectName("ledInput4");
        ledInput4->setGeometry(QRect(20, 420, 54, 17));
        btnQuitter = new QPushButton(centralwidget);
        btnQuitter->setObjectName("btnQuitter");
        btnQuitter->setGeometry(QRect(530, 510, 80, 25));
        txtLogs = new QTextEdit(centralwidget);
        txtLogs->setObjectName("txtLogs");
        txtLogs->setGeometry(QRect(180, 330, 301, 201));
        txtLogs->setReadOnly(true);
        btnMarche = new QPushButton(centralwidget);
        btnMarche->setObjectName("btnMarche");
        btnMarche->setGeometry(QRect(250, 50, 80, 25));
        btnArret = new QPushButton(centralwidget);
        btnArret->setObjectName("btnArret");
        btnArret->setGeometry(QRect(350, 50, 80, 25));
        btnClearLog = new QPushButton(centralwidget);
        btnClearLog->setObjectName("btnClearLog");
        btnClearLog->setGeometry(QRect(490, 330, 80, 25));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 636, 22));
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
        ledInput1->setText(QCoreApplication::translate("MainWindow", "Led Etat Marche", nullptr));
        ledInput2->setText(QCoreApplication::translate("MainWindow", "Led Etat Arret", nullptr));
        ledInput3->setText(QCoreApplication::translate("MainWindow", "ledInput3", nullptr));
        ledInput4->setText(QCoreApplication::translate("MainWindow", "ledInput4", nullptr));
        btnQuitter->setText(QCoreApplication::translate("MainWindow", "Quitter", nullptr));
        btnMarche->setText(QCoreApplication::translate("MainWindow", "Marche", nullptr));
        btnArret->setText(QCoreApplication::translate("MainWindow", "Arret ", nullptr));
        btnClearLog->setText(QCoreApplication::translate("MainWindow", "clear", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
