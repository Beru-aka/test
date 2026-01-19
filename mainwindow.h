#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>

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
    void on_btnConnecter_clicked();

    void on_btnRelay1On_clicked();
    void on_btnRelay1Off_clicked();
    void on_btnRelay2On_clicked();
    void on_btnRelay2Off_clicked();

private:
    Ui::MainWindow *ui;
    QTcpSocket socket;

    quint16 transactionId = 0;

    void ecrireRelais(quint16 relais, bool etat);
};

#endif // MAINWINDOW_H
