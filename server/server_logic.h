#ifndef SERVERLOGIC_H
#define SERVERLOGIC_H

#include <QMap>
#include <QObject>
#include <QTcpServer>
#include <qtcpsocket.h>
#include <qtypes.h>

namespace logic
{

struct ConnectedClient
{
    int id;
    QTcpSocket *socket;
    QString ip;
    bool is_running;
};

class ServerLogic : public QObject
{
    Q_OBJECT

  public:
    explicit ServerLogic(QObject *parent = nullptr);
    bool isRunning() const;
    // start server
    void start();
    // start/stop all clients
    void startAllClients();
    void stopAllClients();
    ~ServerLogic();

  signals:
    void clientsUpdated(const QString &clientId, const QString &ipAddress, bool isConnected);
    void clientsDataUpdated(const QString &clientId, const QString &dataType, const QString &dataContent,
                            const QDateTime &timestamp);
    void logMessage(const QString &message);

  private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onDataReceived();

  private:
    // start/stop for specific client
    void sendStartCommand(QTcpSocket *socket, const qint16 id);
    void sendStopCommand(QTcpSocket *socket, const qint16 id);
    // actual server
    QTcpServer *_tcp_server;
    // since no load prerequesites is given, use naive algorithm to find socket
    qint16 findClientId(const QTcpSocket *socket);
    QVector<ConnectedClient> _clients;
    // connection counter for new connections
    qint16 _connection_id = 0;
};
} // namespace logic

#endif // SERVERLOGIC_H