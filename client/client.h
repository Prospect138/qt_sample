#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QTimer>
#include <qthread.h>

class Client : public QObject
{
    Q_OBJECT

  public:
    explicit Client(QObject *parent = nullptr);
    void connectToServer();

  private slots:
    void onConnected();
    void onReadyRead();

  private:
    void sendData();
    QTcpSocket *_socket;
    QTimer *_timer;
    QThread *_clientThread;
};

#endif // CLIENT_H