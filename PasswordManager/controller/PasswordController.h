#pragma once

#include <QString>
#include "database/PasswordRepository.h"

class PasswordController
{
public:
    bool addPassword(int userId,
        const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes,
        QString& errorMessage);
    bool getUsername(int userId, QString& username);
    bool changeUsername(int userId,
        const QString& newUsername,
        QString& error);
    bool changeMasterPassword(int userId,
        const QString& currentPassword,
        const QString& newPassword,
        QString& error);
    bool updatePassword(int id,
        const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes,
        QString& error);
    bool deletePassword(int passwordId, QString& error);


    QList<PasswordItem> getPasswordsForUser(int userId);
};
