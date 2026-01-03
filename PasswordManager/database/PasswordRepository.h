#pragma once

#include <QString>
#include <QList>

#include "../core/PasswordItem.h"
class PasswordRepository
{
public:
    bool addPassword(int userId,
        const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes);
    bool getUsernameById(int userId, QString& username);
    bool usernameExists(const QString& username);
    bool updateUsername(int userId, const QString& newUsername);
    bool getUserPassword(int userId, QString& password);
    bool updateUserPassword(int userId, const QString& newPassword);
    bool updatePassword(int id,
        const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes);
    bool deletePassword(int passwordId);


    QList<PasswordItem> getPasswordsByUser(int userId);


};


