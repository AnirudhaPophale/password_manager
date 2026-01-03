#pragma once
#include <QString>
#include <QVariantMap>



class UserRepository
{
public:
    
    bool usernameExists(const QString& username);
    bool emailExists(const QString& email);

    bool createUser(const QString& username,
        const QString& email,
        const QString& password);
    QVariantMap getUserByUsername(const QString& username);
};
