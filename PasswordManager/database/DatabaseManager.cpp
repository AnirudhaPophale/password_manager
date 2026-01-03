#include "DatabaseManager.h"
#include <QSqlError>
#include <QDebug>

DatabaseManager::DatabaseManager()
{
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connect()
{
    if (QSqlDatabase::contains("postgres_connection"))
        m_db = QSqlDatabase::database("postgres_connection");
    else
        m_db = QSqlDatabase::addDatabase("QPSQL", "postgres_connection");

    m_db.setHostName("localhost");
    m_db.setDatabaseName("password_manager_db");   
    m_db.setUserName("postgres");              
    m_db.setPassword("12@Anirudha34");          
    m_db.setPort(5432);

    if (!m_db.open()) {
        qDebug() << "Db connection failed:";
        qDebug() << m_db.lastError().text();
        return false;
    }

    qDebug() << "Db connected successfully";
    return true;
}

QSqlDatabase DatabaseManager::database() const
{
    return m_db;
}
