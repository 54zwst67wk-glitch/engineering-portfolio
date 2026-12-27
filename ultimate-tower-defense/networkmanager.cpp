#include "networkmanager.h"
#include <QUdpSocket>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QNetworkDatagram>
#include <QDataStream>

const quint16 DISCOVERY_PORT = 45454;
const quint16 GAME_PORT = 45455;

NetworkManager::NetworkManager(QObject *parent) : QObject(parent), m_role(None) {
    m_discoverySocket = new QUdpSocket(this);
    m_broadcastTimer = new QTimer(this);
    m_server = new QTcpServer(this);
    m_clientSocket = new QTcpSocket(this);

    connect(m_discoverySocket, &QUdpSocket::readyRead, this, &NetworkManager::onReadyReadUdp);
    connect(m_broadcastTimer, &QTimer::timeout, this, &NetworkManager::broadcastGame);
    connect(m_server, &QTcpServer::newConnection, this, &NetworkManager::onNewConnection);
    connect(m_clientSocket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyReadTcp);
    connect(m_clientSocket, &QTcpSocket::disconnected, this, &NetworkManager::gameDisconnected);
}

NetworkManager::~NetworkManager() {
    disconnect();
}

void NetworkManager::startHosting(const QString& hostName) {
    disconnect();
    m_role = Host;
    m_hostName = hostName;
    if (!m_server->listen(QHostAddress::Any, GAME_PORT)) return;
    m_broadcastTimer->start(2000);
}

void NetworkManager::discoverGames() {
    disconnect();
    m_discoverySocket->bind(QHostAddress::AnyIPv4, DISCOVERY_PORT, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
}

void NetworkManager::joinGame(const QHostAddress& address) {
    disconnect();
    m_role = Client;
    m_clientSocket->connectToHost(address, GAME_PORT);
    connect(m_clientSocket, &QTcpSocket::connected, this, &NetworkManager::connectedAsClient);
}

void NetworkManager::broadcastGame() {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream << m_hostName;
    m_discoverySocket->writeDatagram(data, QHostAddress::Broadcast, DISCOVERY_PORT);
}

void NetworkManager::onReadyReadUdp() {
    while (m_discoverySocket->hasPendingDatagrams()) {
        QNetworkDatagram datagram = m_discoverySocket->receiveDatagram();
        QDataStream stream(datagram.data());
        QString hostName;
        stream >> hostName;
        emit hostDiscovered(hostName, datagram.senderAddress());
    }
}

void NetworkManager::onReadyReadTcp() {
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) socket = m_clientSocket;

    while(socket && socket->bytesAvailable() > 0) {
        emit dataReceived(socket->readAll());
    }
}

void NetworkManager::onNewConnection() {
    if (m_role == Host) {
        QTcpSocket* client = m_server->nextPendingConnection();
        m_clients.append(client);
        connect(client, &QTcpSocket::readyRead, this, &NetworkManager::onReadyReadTcp);
        connect(client, &QTcpSocket::disconnected, this, &NetworkManager::onSocketDisconnected);
        emit newClientConnected();
    }
}

void NetworkManager::onSocketDisconnected() {
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (socket) {
        m_clients.removeAll(socket);
        socket->deleteLater();
        emit gameDisconnected();
    }
}

void NetworkManager::sendData(const QByteArray& data) {
    if (m_role == Host) {
        for (QTcpSocket* client : m_clients) {
            client->write(data);
        }
    } else if (m_role == Client) {
        m_clientSocket->write(data);
    }
}

void NetworkManager::disconnect() {
    m_broadcastTimer->stop();
    if(m_server->isListening()) m_server->close();
    for(QTcpSocket* s : m_clients) {
        s->disconnectFromHost();
    }
    qDeleteAll(m_clients);
    m_clients.clear();
    if(m_clientSocket->isOpen()) m_clientSocket->disconnectFromHost();
    if(m_discoverySocket->isOpen()) m_discoverySocket->close();
    m_role = None;
}
