#pragma once

#include <QSqlDatabase>

class DatabaseManager
{
public:
    static DatabaseManager& instance();

    bool connect();                 
    QSqlDatabase database() const;  

private:
    DatabaseManager();              
    QSqlDatabase m_db;
};
