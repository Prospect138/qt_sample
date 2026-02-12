#include "server_logic.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QTcpSocket>
#include <algorithm>
#include <qabstractsocket.h>
#include <qobject.h>
#include <qtcpserver.h>
#include <qtcpsocket.h>
#include <qtypes.h>

namespace logic
{

ServerLogic::ServerLogic(QObject *parent) : QObject(parent), _tcp_server(new QTcpServer(this))
{
    // connect QTcpServer signals to handle connections and acceptError
    connect(_tcp_server, &QTcpServer::newConnection, this, &ServerLogic::onNewConnection);
    connect(_tcp_server, &QTcpServer::acceptError, this, [this](QAbstractSocket::SocketError socketError) {
        emit logMessage("Server accept error: " + _tcp_server->errorString());
    });
}

bool ServerLogic::isRunning() const
{
    return _tcp_server->isListening();
}

void ServerLogic::start()
{
    // start lister server
    if (!(_tcp_server->listen(QHostAddress::LocalHost, 12345)))
    {
        emit logMessage("Failed to start server: " + _tcp_server->errorString());
        return;
    }
    emit logMessage("Server started on port 12345");
}

void ServerLogic::stop()
{
    // stop server
    if (_tcp_server->isListening())
    {
        _tcp_server->close();
    }

    // free clients and their sockets
    for (auto &client : _clients)
    {
        if (client.socket)
        {
            client.socket->disconnect(this);
            client.socket->disconnectFromHost();
            if (client.socket->state() != QAbstractSocket::UnconnectedState)
            {
                client.socket->waitForDisconnected(500);
            }
            client.socket->deleteLater();
        }
    }
    _clients.clear();
    emit logMessage("Server stopped");
}

void ServerLogic::startAllClients()
{
    for (auto &client : _clients)
    {
        sendStartCommand(client.socket, client.id);
    }
}

void ServerLogic::stopAllClients()
{
    for (auto &client : _clients)
    {
        sendStopCommand(client.socket, client.id);
    }
}

qint16 ServerLogic::findClientId(const QTcpSocket *socket)
{
    // since no load prerequesites is given, use naive algorithm to find socket
    qint16 client_id = -1;
    for (const auto &client : _clients)
    {
        if (client.socket == socket)
        {
            client_id = client.id;
            break;
        }
    }
    return client_id;
}

void ServerLogic::sendStartCommand(QTcpSocket *socket, const qint16 id)
{
    if (socket)
    {
        QJsonObject confirmation;
        confirmation["type"] = "CommandStart";
        confirmation["clientId"] = id;

        QJsonDocument doc(confirmation);
        socket->write(doc.toJson());
        socket->flush();
        emit logMessage("Command start for client" + QString::number(id) + " is sent");
    }
    else
    {
        emit logMessage("Error: socket is null");
    }
}

void ServerLogic::sendStopCommand(QTcpSocket *socket, const qint16 id)
{
    if (socket)
    {
        QJsonObject confirmation;
        confirmation["type"] = "CommandStop";
        confirmation["clientId"] = id;

        QJsonDocument doc(confirmation);
        socket->write(doc.toJson());
        socket->flush();
        emit logMessage("Command stop for client" + QString::number(id) + " is sent");
    }
    else
    {
        emit logMessage("Error: socket is null");
    }
}

void ServerLogic::onNewConnection()
{
    QTcpSocket *client_socket = _tcp_server->nextPendingConnection();
    if (!client_socket)
        return;

    connect(client_socket, &QTcpSocket::disconnected, this, &ServerLogic::onClientDisconnected);
    ConnectedClient client{_connection_id, client_socket, client_socket->peerAddress().toString(), false};
    emit clientsUpdated(QString::number(_connection_id), client_socket->peerAddress().toString(), true);
    _clients.push_back(std::move(client));

    connect(client_socket, &QTcpSocket::readyRead, this, &ServerLogic::onDataReceived);

    _connection_id++;
}

void ServerLogic::onDataReceived()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket)
        return;

    while (socket->canReadLine())
    {
        QByteArray data = socket->readLine().trimmed();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isNull() && doc.isObject())
        {
            QJsonObject obj = doc.object();
            QString data_type = obj["type"].toString();
            QJsonDocument payloadDoc(obj["payload"].toObject());
            QString payload = payloadDoc.toJson(QJsonDocument::Compact);
            QString client_id_str = QString::number(findClientId(socket));
            emit clientsDataUpdated(client_id_str, data_type, payload, QDateTime::currentDateTime());
        }
        else
        {
            emit logMessage("Json is null or not an object");
        }
    }
}

void ServerLogic::onClientDisconnected()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket)
        return;

    auto it = std::remove_if(_clients.begin(), _clients.end(),
                             [&](const ConnectedClient &client) { return client.socket == socket; });
    if (it != _clients.end())
    {
        QString client_id_str = QString::number(it->id);
        emit logMessage("Client disconnected: " + it->ip);
        emit clientsUpdated(client_id_str, it->ip, false);

        _clients.erase(it);
    }
    socket->deleteLater();
}

ServerLogic::~ServerLogic()
{
    _tcp_server->close();

    for (auto &client : _clients)
    {
        if (client.socket)
        {
            client.socket->disconnect(this);
            client.socket->abort();
            delete client.socket;
        }
    }
    _clients.clear();
}
} // namespace logic