#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>
#include <QTimer>
#include <QLabel>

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
    void on_btnDeconnecter_clicked();
    void on_btnMarche_clicked();
    void on_btnReculer_clicked();
    void on_btnArret_clicked();
    void on_btnQuitter_clicked();
    void on_btnClearLog_clicked();

private:
    Ui::MainWindow *ui;
    QTcpSocket socket;
    QTimer timerCapteurs;

    bool tapisEnMarche = false;
    bool tapisRecule = false;
    bool etatCapteur2Precedent = false;
    quint16 transactionId = 0;

    void ecrire1Bit(int adresse, bool valeur);
    bool lireEntreeTOR(int adresse);

    void surveillerCapteurs();

    void avancerTapis();
    void reculerTapis();
    void arreterTapis();
    void deconnecterTapis();

    void setLed(QLabel *led, bool etat);
    void ajouterLog(const QString &message);
};

#endif // MAINWINDOW_H
