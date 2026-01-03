#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QDebug>

#include "core/PasswordManager.h"
#include "database/DatabaseManager.h"


QString loadQss(const QString& path)
{
    QFile file(path);
    if (!file.open(QFile::ReadOnly)) {
        qWarning() << "Failed to load QSS:" << path;
        return "";
    }
    return file.readAll();
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

   
    QString style;
    style += loadQss(":/styles/styles.qss");
    style += loadQss(":/Login/login.qss");
    style += loadQss(":/Dashboard/dashboard.qss");
    style += loadQss(":/Settings/settings.qss");
    style += loadQss(":/Signup/signup.qss");
    style += loadQss(":/AddNew/addnew.qss");
    style += loadQss(":/Settings/ManagePasswords/editpassworddialog.qss");

    app.setStyleSheet(style);


    if (!DatabaseManager::instance().connect()) {
        return -1;
    }

    
    PasswordManager w;
    w.show();

    return app.exec();
}
