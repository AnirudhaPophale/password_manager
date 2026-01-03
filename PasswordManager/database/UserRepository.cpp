#include "UserRepository.h"
#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

bool UserRepository::usernameExists(const QString& username)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT 1 FROM users WHERE username = :username");
    query.bindValue(":username", username);
    query.exec();
    return query.next();
}
bool UserRepository::emailExists(const QString& email)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT 1 FROM users WHERE email = :email");
    query.bindValue(":email", email);
    query.exec();
    return query.next();
}
bool UserRepository::createUser(const QString& username,
    const QString& email,
    const QString& password)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "INSERT INTO users (username, email, password_hash) "
        "VALUES (:username, :email, :password)"
    );

    query.bindValue(":username", username);
    query.bindValue(":email", email);
    query.bindValue(":password", password);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return true;
}
QVariantMap UserRepository::getUserByUsername(const QString& username)
{
    QVariantMap user;

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT id, username, email, password_hash "
        "FROM users WHERE username = :username"
    );
    query.bindValue(":username", username);

    if (!query.exec()) {
        qDebug() << "getUserByUsername error:" << query.lastError().text();
        return user;
    }

    if (query.next()) {
        user["id"] = query.value("id");
        user["username"] = query.value("username");
        user["email"] = query.value("email");
        user["password_hash"] = query.value("password_hash");
    }

    return user;
}

