#include "IpcServer.h"
#include "../AppState.h"
#include <QLocalSocket>
#include <QJsonDocument>
#include <QJsonObject>

IpcServer::IpcServer(QObject* parent) : QObject(parent) {}

void IpcServer::start()
{
    QLocalServer::removeServer("PasswordManager_IPC");
    server.listen("PasswordManager_IPC");

    connect(&server, &QLocalServer::newConnection,
        this, &IpcServer::handleConnection);
}

void IpcServer::handleConnection()
{
    QLocalSocket* socket = server.nextPendingConnection();

    connect(socket, &QLocalSocket::readyRead, [socket]() {
        socket->readAll();  

        QJsonObject obj;
        obj["userId"] = AppState::currentUserId;

        socket->write(QJsonDocument(obj).toJson());
        socket->flush();
        socket->disconnectFromServer();
        });
}
