#pragma once
#include <QString>

class AuthController
{
public:
    bool usernameExists(const QString& username);
    bool emailExists(const QString& email);
    bool signup(const QString& username,
        const QString& email,
        const QString& password,
        QString& errorMessage);
    bool login(const QString& username,
        const QString& password,
        int& userId,
        QString& errorMessage);


};
