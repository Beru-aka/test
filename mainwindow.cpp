#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QHostAddress>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    socket.close();
    delete ui;
}

void MainWindow::on_btnConnecter_clicked()
{
    if (socket.state() == QAbstractSocket::ConnectedState) {
        qDebug() << "Déjà connecté";
        return;
    }

    socket.connectToHost(QHostAddress("192.168.1.2"), 502);

    if (!socket.waitForConnected(3000)) {
        qDebug() << "Erreur de connexion :" << socket.errorString();
    } else {
        qDebug() << "Connecté au X-332";
    }
}

void MainWindow::ecrireRelais(quint16 relais, bool etat)
{
    if (socket.state() != QAbstractSocket::ConnectedState) {
        qDebug() << "Socket non connecté";
        return;
    }

    QByteArray trame;
    transactionId++;

    trame.append(char(transactionId >> 8));
    trame.append(char(transactionId & 0xFF));
    trame.append(char(0x00));
    trame.append(char(0x00));
    trame.append(char(0x00));
    trame.append(char(0x06));
    trame.append(char(0x01));

    trame.append(char(0x05));
    trame.append(char(relais >> 8));
    trame.append(char(relais & 0xFF));

    if (etat) {
        trame.append(char(0xFF));
        trame.append(char(0x00));
    } else {
        trame.append(char(0x00));
        trame.append(char(0x00));
    }

    socket.write(trame);
    socket.waitForBytesWritten();

    qDebug() << "Relais" << relais + 1 << (etat ? "ON" : "OFF");
}

void MainWindow::on_btnRelay1On_clicked()
{
    ecrireRelais(0, true);
}

void MainWindow::on_btnRelay1Off_clicked()
{
    ecrireRelais(0, false);
}

void MainWindow::on_btnRelay2On_clicked()
{
    ecrireRelais(1, true);
}

void MainWindow::on_btnRelay2Off_clicked()
{
    ecrireRelais(1, false);
}
