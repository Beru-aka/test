#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QThread>

// ===================================================
// CONSTRUCTEUR
// ===================================================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(&timerCapteurs, &QTimer::timeout,
            this, &MainWindow::surveillerCapteurs);
    timerCapteurs.start(100);

    ajouterLog("Application démarrée");
}

// ===================================================
// DESTRUCTEUR
// ===================================================
MainWindow::~MainWindow()
{
    socket.close();
    delete ui;
}

// ===================================================
// LOG
// ===================================================
void MainWindow::ajouterLog(const QString &message)
{
    QString h = QDateTime::currentDateTime().toString("HH:mm:ss");
    ui->txtLogs->append("[" + h + "] " + message);
}

// ===================================================
// LED
// ===================================================
void MainWindow::setLed(QLabel *led, bool etat)
{
    if (etat) {
        led->setStyleSheet(
            "background-color:#2ECC71;"
            "border-radius:8px;"
            "border:1px solid #1E8449;"
            );
    } else {
        led->setStyleSheet(
            "background-color:#E74C3C;"
            "border-radius:8px;"
            "border:1px solid #922B21;"
            );
    }
}

// ===================================================
// CONNEXION
// ===================================================
void MainWindow::on_btnConnecter_clicked()
{
    ajouterLog("Connexion au X-332...");
    socket.connectToHost("192.168.1.122", 502);

    if (socket.waitForConnected(3000))
        ajouterLog("Connexion établie");
    else
        ajouterLog("Erreur de connexion");
}

// ===================================================
// ECRITURE COIL FC05
// ===================================================
void MainWindow::ecrire1Bit(int adresse, bool valeur)
{
    if (socket.state() != QAbstractSocket::ConnectedState)
        return;

    transactionId++;

    QByteArray trame;
    trame.append(char(transactionId >> 8));
    trame.append(char(transactionId & 0xFF));
    trame.append(char(0x00));
    trame.append(char(0x00));
    trame.append(char(0x00));
    trame.append(char(0x06));
    trame.append(char(0x01));
    trame.append(char(0x05));
    trame.append(char(adresse >> 8));
    trame.append(char(adresse & 0xFF));
    trame.append(valeur ? char(0xFF) : char(0x00));
    trame.append(char(0x00));

    socket.write(trame);
    socket.waitForBytesWritten();
    QThread::msleep(60);
}

// ===================================================
// LECTURE ENTREE TOR FC02
// ===================================================
bool MainWindow::lireEntreeTOR(int adresse)
{
    if (socket.state() != QAbstractSocket::ConnectedState)
        return false;

    transactionId++;

    QByteArray trame;
    trame.append(char(transactionId >> 8));
    trame.append(char(transactionId & 0xFF));
    trame.append(char(0x00));
    trame.append(char(0x00));
    trame.append(char(0x00));
    trame.append(char(0x06));
    trame.append(char(0x01));
    trame.append(char(0x02));
    trame.append(char(adresse >> 8));
    trame.append(char(adresse & 0xFF));
    trame.append(char(0x00));
    trame.append(char(0x01));

    socket.write(trame);
    socket.waitForReadyRead(500);

    QByteArray rep = socket.readAll();
    if (rep.size() < 10)
        return false;

    return (rep[9] & 0x01);
}

// ===================================================
// SURVEILLANCE
// ===================================================
void MainWindow::surveillerCapteurs()
{
    bool capteur1 = lireEntreeTOR(0);
    bool capteur2 = lireEntreeTOR(1);


    // Sécurité
    if (capteur1 && tapisEnMarche) {
        arreterTapis();
        ajouterLog("Capteur 1 → arrêt de sécurité");
    }

    // Objet détecté
    if (capteur2 && !etatCapteur2Precedent) {
        ajouterLog("Objet détecté sur le tapis");
    }
    etatCapteur2Precedent = capteur2;

    // LEDs
    // AVANCE uniquement
    setLed(ui->ledInput1, tapisEnMarche && !tapisRecule);

    // ARRET
    setLed(ui->ledInput2, !tapisEnMarche);

    // RECUL
    setLed(ui->ledInput3, tapisEnMarche && tapisRecule);
}

// ===================================================
// TAPIS
// ===================================================
void MainWindow::avancerTapis()
{
    arreterTapis();

    ecrire1Bit(0, true);
    ecrire1Bit(1, true);
    ecrire1Bit(12, true);
    ecrire1Bit(13, false);

    tapisEnMarche = true;
    tapisRecule = false;
    ajouterLog("Tapis AVANCE");
}

void MainWindow::reculerTapis()
{
    arreterTapis();

    ecrire1Bit(0, true);
    ecrire1Bit(2, true);
    ecrire1Bit(12, true);
    ecrire1Bit(13, false);

    tapisEnMarche = true;
    tapisRecule = true;
    ajouterLog("Tapis RECULE");
}

void MainWindow::arreterTapis()
{
    ecrire1Bit(0, false);
    ecrire1Bit(1, false);
    ecrire1Bit(2, false);
    ecrire1Bit(12, false);
    ecrire1Bit(13, true);

    tapisEnMarche = false;
    tapisRecule = false;
    ajouterLog("Tapis ARRETE");
}

// ===================================================
// BOUTONS
// ===================================================
void MainWindow::on_btnMarche_clicked()
{
    if (lireEntreeTOR(0)) {
        ajouterLog("Démarrage refusé : capteur 1 actif");
        return;
    }
    avancerTapis();
}

void MainWindow::on_btnReculer_clicked() { reculerTapis(); }
void MainWindow::on_btnArret_clicked()   { arreterTapis(); }
void MainWindow::on_btnQuitter_clicked() { close(); }

void MainWindow::on_btnClearLog_clicked()
{
    ui->txtLogs->clear();
    ajouterLog("Logs effacés");
}

void MainWindow::on_btnDeconnecter_clicked()
{
    deconnecterTapis();
}

// ===================================================
// DECONNEXION
// ===================================================
void MainWindow::deconnecterTapis()
{
    if (socket.state() == QAbstractSocket::ConnectedState) {
        arreterTapis();
        socket.disconnectFromHost();
        if (socket.state() != QAbstractSocket::UnconnectedState)
            socket.waitForDisconnected(3000);
        ajouterLog("Déconnexion du X-332 réussie");
    } else {
        ajouterLog("X-332 déjà déconnecté");
    }
}
