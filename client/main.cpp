#include <QApplication>
#include <QSystemTrayIcon>
#include <QUdpSocket>
#include <QMenu>
#include <QIcon>
#include <QMessageBox>

class Client : public QObject {
    Q_OBJECT

public:
    Client(QObject *parent = nullptr) : QObject(parent) {
        if (!QSystemTrayIcon::isSystemTrayAvailable()) {
            QMessageBox::critical(nullptr, "Error", "System tray not available!");
            exit(1);
        }

        trayIcon = new QSystemTrayIcon(QIcon::fromTheme("dialog-information"));
        trayIcon->setToolTip("UDP Client");
        trayIcon->show();

        socket.bind(45454, QUdpSocket::ShareAddress);
        connect(&socket, &QUdpSocket::readyRead, this, &Client::onReadyRead);
    }

private slots:
    void onReadyRead() {
        while (socket.hasPendingDatagrams()) {
            QByteArray datagram;
            datagram.resize(socket.pendingDatagramSize());
            socket.readDatagram(datagram.data(), datagram.size());

            QString message = QString::fromUtf8(datagram);
            trayIcon->showMessage("Новое сообщение", message, QSystemTrayIcon::Information, 5000);
        }
    }

private:
    QUdpSocket socket;
    QSystemTrayIcon *trayIcon;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    Client client;
    return app.exec();
}

#include "main.moc"
