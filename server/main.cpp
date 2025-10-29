#include <QCoreApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QUdpSocket>
#include <QDateTime>
#include <QTextStream>
#include <QDebug>

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    if (argc < 6) {
        qCritical() << "Usage: server <DB_TYPE> <HOST> <DB_NAME> <USER> <PASSWORD>";
        return 1;
    }

    QString dbType = argv[1];
    QString host = argv[2];
    QString dbName = argv[3];
    QString user = argv[4];
    QString password = argv[5];

    QSqlDatabase db = QSqlDatabase::addDatabase(dbType);
    db.setHostName(host);
    db.setDatabaseName(dbName);
    db.setUserName(user);
    db.setPassword(password);

    if (!db.open()) {
        qCritical() << "Database error:" << db.lastError().text();
        return 1;
    }

    QSqlQuery createTable;
    createTable.exec("CREATE TABLE IF NOT EXISTS messages (id INTEGER PRIMARY KEY AUTOINCREMENT, msg TEXT, timestamp DATETIME)");

    QUdpSocket socket;
    QHostAddress broadcast = QHostAddress::Broadcast;
    quint16 port = 45454;

    QTextStream input(stdin);
    qInfo() << "Enter messages to send to clients. Press Ctrl+C to exit.";

    while (true) {
        qInfo() << "\nMessage:";
        QString message = input.readLine();

        if (message.trimmed().isEmpty())
            continue;

        QByteArray datagram = message.toUtf8();
        socket.writeDatagram(datagram, broadcast, port);

        QSqlQuery insert;
        insert.prepare("INSERT INTO messages (msg, timestamp) VALUES (?, ?)");
        insert.addBindValue(message);
        insert.addBindValue(QDateTime::currentDateTime());
        if (!insert.exec())
            qWarning() << "Insert failed:" << insert.lastError().text();
    }

    return app.exec();
}
