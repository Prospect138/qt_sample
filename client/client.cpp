#include "client.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QRandomGenerator>
#include <QTimer>
#include <memory>
#include <qjsondocument.h>
#include <qjsonobject.h>
#include <qobject.h>

Client::Client(QObject *parent) : QObject(parent), _socket(new QTcpSocket(this)), _timer(new QTimer(this))
{
    connect(_socket, &QTcpSocket::connected, this, &Client::onConnected);
    connect(_socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
    // reconnect when disconnected
    connect(_socket, &QTcpSocket::disconnected, this, [this]() {
        _timer->stop();
        qDebug() << "Disconnected. Retrying...";
        connectToServer();
    });
    // random interval
    _timer->setInterval(QRandomGenerator::global()->bounded(10, 100));
    connect(_timer, &QTimer::timeout, this, &Client::sendData);
    connectToServer();
}

void Client::connectToServer()
{
    _socket->connectToHost("localhost", 12345);
    if (!_socket->waitForConnected(5000))
    {
        qDebug() << "Failed to connect: " << _socket->errorString();
        // retry after 5 seconds
        QTimer::singleShot(5000, this, &Client::connectToServer);
    }
}

void Client::onConnected()
{
    qDebug() << "Connected, awating start command";
}

void Client::onReadyRead()
{
    QByteArray data = _socket->readAll();
    if (!data.isEmpty())
    {
        // command processing
        QJsonDocument confirmation = QJsonDocument::fromJson(data);
        if (confirmation.isObject())
        {
            QJsonObject obj = confirmation.object();
            QString type = obj["type"].toString();
            if (type == "CommandStart")
            {
                qDebug() << "Get command start: " << data;
                _timer->start();
            }
            else if (type == "CommandStop")
            {
                _timer->stop();
                qDebug() << "Get command stop: " << data;
            }
        }
        else
        {
            qDebug() << "Json is not an object";
        }
    }
    else
    {
        qDebug() << "Recieved data is empty";
    }
}

void Client::sendData()
{
    QJsonObject data;
    QJsonObject payload;

    // generate random data by type
    int type = QRandomGenerator::global()->bounded(3);
    switch (type)
    {
    case 0:
        data["type"] = "NetworkMetrics";
        payload["bandwidth"] = QRandomGenerator::global()->bounded(100, 500);
        payload["latency"] = QRandomGenerator::global()->bounded(1, 20);
        payload["packet_loss"] = QRandomGenerator::global()->bounded(0, 10);
        data["payload"] = payload;
        break;
    case 1:
        data["type"] = "DeviceStatus";
        payload["uptime"] = QRandomGenerator::global()->bounded(3600, 86400);
        payload["cpu_usage"] = QRandomGenerator::global()->bounded(1, 100);
        payload["memory_usage"] = QRandomGenerator::global()->bounded(20, 90);
        data["payload"] = payload;
        break;
    case 2:
        data["type"] = "Log";
        payload["message"] = "Sample log message";
        payload["severity"] = "INFO";
        data["payload"] = payload;
        break;
    }

    QJsonDocument doc(data);
    _socket->write(doc.toJson(QJsonDocument::Compact) + "\n");
}