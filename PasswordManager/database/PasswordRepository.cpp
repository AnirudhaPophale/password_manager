#include "PasswordRepository.h"
#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVariant>
bool PasswordRepository::addPassword(int userId,
    const QString& site,
    const QString& username,
    const QString& password,
    const QString& notes)
{
    QSqlQuery query(DatabaseManager::instance().database());

    query.prepare(
        "INSERT INTO passwords (user_id, site, username, password, notes) "
        "VALUES (:user_id, :site, :username, :password, :notes)"
    );

    query.bindValue(":user_id", userId);
    query.bindValue(":site", site);
    query.bindValue(":username", username);
    query.bindValue(":password", password);
    query.bindValue(":notes", notes);

    if (!query.exec()) {
        qDebug() << "addPassword error:" << query.lastError().text();
        return false;
    }

    return true;
}



QList<PasswordItem> PasswordRepository::getPasswordsByUser(int userId)
{
    QList<PasswordItem> list;
    QSqlQuery query(DatabaseManager::instance().database());

    query.prepare(
        "SELECT id, site, username, password, notes "
        "FROM passwords WHERE user_id = :userId"
    );
    query.bindValue(":userId", userId);

    if (!query.exec())
        return list;

    while (query.next()) {
        PasswordItem item;
        item.id = query.value(0).toInt();      
        item.site = query.value(1).toString();
        item.username = query.value(2).toString();
        item.password = query.value(3).toString();
        item.note = query.value(4).toString();
        list.append(item);
    }

    return list;
}

bool PasswordRepository::getUsernameById(int userId, QString& username)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT username FROM users WHERE id = :id");
    query.bindValue(":id", userId);

    if (!query.exec() || !query.next())
        return false;

    username = query.value(0).toString();
    return true;
}

bool PasswordRepository::usernameExists(const QString& username)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT id FROM users WHERE username = :username");
    query.bindValue(":username", username);

    if (!query.exec())
        return false;

    return query.next();
}

bool PasswordRepository::updateUsername(int userId,
    const QString& newUsername)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "UPDATE users SET username = :username WHERE id = :id"
    );
    query.bindValue(":username", newUsername);
    query.bindValue(":id", userId);

    return query.exec();
}
bool PasswordRepository::getUserPassword(int userId, QString& password)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT password_hash FROM users WHERE id = :id");

    query.bindValue(":id", userId);

    if (!query.exec() || !query.next())
        return false;

    password = query.value(0).toString();
    return true;
}

bool PasswordRepository::updateUserPassword(int userId,
    const QString& newPassword)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "UPDATE users SET password_hash = :password WHERE id = :userId"
    );

    query.bindValue(":password", newPassword); 
    query.bindValue(":userId", userId);        

    return query.exec();
}
bool PasswordRepository::updatePassword(int passwordId,
    const QString& site,
    const QString& username,
    const QString& password,
    const QString& note)
{
    QSqlQuery query(DatabaseManager::instance().database());

    query.prepare(
        "UPDATE passwords "
        "SET site = :site, username = :username, password = :password, notes = :notes "
        "WHERE id = :id"
    );

    query.bindValue(":site", site);
    query.bindValue(":username", username);
    query.bindValue(":password", password);
    query.bindValue(":notes", note);
    query.bindValue(":id", passwordId);

    if (!query.exec()) {
        qDebug() << "Update password failed:" << query.lastError().text();
        return false;
    }

    return true;
}
bool PasswordRepository::deletePassword(int passwordId)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("DELETE FROM passwords WHERE id = :id");
    query.bindValue(":id", passwordId);

    if (!query.exec()) {
        qDebug() << "Delete password failed:" << query.lastError().text();
        return false;
    }
    return true;
}
