#pragma once
#include <QLocalServer>
#include <QObject>

class IpcServer : public QObject {
    Q_OBJECT
public:
    explicit IpcServer(QObject* parent = nullptr);
    void start();

private slots:
    void handleConnection();

private:
    QLocalServer server;
};
