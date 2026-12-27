#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QList>
#include <QHostAddress>

// Forward declarations to avoid circular includes
class QUdpSocket;
class QTcpServer;
class QTcpSocket;
class QTimer;

class NetworkManager : public QObject {
    Q_OBJECT

public:
    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager();
    enum Role { None, Host, Client };

    void startHosting(const QString& hostName);
    void discoverGames();
    void joinGame(const QHostAddress& address);
    void sendData(const QByteArray& data);
    Role getRole() const { return m_role; }
    void disconnect();

signals:
    void hostDiscovered(const QString& hostName, const QHostAddress& address);
    void connectedAsClient();
    void newClientConnected();
    void dataReceived(const QByteArray& data);
    void gameDisconnected();

private slots:
    void onReadyReadUdp();
    void onReadyReadTcp();
    void onNewConnection();
    void onSocketDisconnected();
    void broadcastGame();

private:
    Role m_role;
    QString m_hostName;
    QUdpSocket* m_discoverySocket;
    QTimer* m_broadcastTimer;
    QTcpServer* m_server;
    QList<QTcpSocket*> m_clients;
    QTcpSocket* m_clientSocket;
};

#endif // NETWORKMANAGER_H
