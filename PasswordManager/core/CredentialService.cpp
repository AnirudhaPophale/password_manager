#include "CredentialService.h"
#include "database/DatabaseManager.h"

#include <QSqlQuery>
#include <QVariant>

CredentialResult CredentialService::getCredentialsForSite(int userId, const QString& site)
{
    CredentialResult result;

    QSqlQuery query(DatabaseManager::instance().database());

    query.prepare(
        "SELECT site, username, password "
        "FROM passwords "
        "WHERE user_id = :user_id "
        "AND site ILIKE :site "
        "ORDER BY id DESC "
        "LIMIT 1"
    );

    query.bindValue(":user_id", userId);
    query.bindValue(":site", "%" + site + "%");

    if (!query.exec())
        return result;

    if (query.next()) {
        result.found = true;
        result.userId = userId;
        result.site = query.value("site").toString();
        result.username = query.value("username").toString();
        result.password = query.value("password").toString();
    }

    return result;
}
