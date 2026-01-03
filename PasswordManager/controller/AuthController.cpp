#include "AuthController.h"
#include "../database/UserRepository.h"
#include <QRegularExpression>

bool AuthController::signup(const QString& username,
    const QString& email,
    const QString& password,
    QString& errorMessage)
{
    UserRepository repo;

   

    if (password.length() < 8) {
        errorMessage = "Password must be at least 8 characters long";
        return false;
    }

    if (!password.contains(QRegularExpression("[A-Z]"))) {
        errorMessage = "Password must contain at least one uppercase letter";
        return false;
    }

    if (!password.contains(QRegularExpression("[a-z]"))) {
        errorMessage = "Password must contain at least one lowercase letter";
        return false;
    }

    if (!password.contains(QRegularExpression("[0-9]"))) {
        errorMessage = "Password must contain at least one number";
        return false;
    }

    if (!password.contains(QRegularExpression("[^A-Za-z0-9]"))) {
        errorMessage = "Password must contain at least one symbol (e.g. @, #, $, !)";
        return false;
    }

  

    QRegularExpression emailRegex(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)"
    );

    if (!emailRegex.match(email).hasMatch()) {
        errorMessage = "Please enter a valid email address";
        return false;
    }

   
    if (repo.usernameExists(username)) {
        errorMessage = "Username already exists";
        return false;
    }

    if (repo.emailExists(email)) {
        errorMessage = "Email already registered";
        return false;
    }

    

    bool created = repo.createUser(username, email, password);

    if (!created) {
        errorMessage = "User not created";
        return false;
    }

    return true;
}


bool AuthController::login(const QString& username,
    const QString& password,
    int& userId,
    QString& errorMessage)
{
    UserRepository repo;

    QVariantMap user = repo.getUserByUsername(username);

    if (user.isEmpty()) {
        errorMessage = "User does not exist";
        return false;
    }

    QString storedPassword = user["password_hash"].toString();

    if (password != storedPassword) {
        errorMessage = "Invalid password";
        return false;
    }

    userId = user["id"].toInt();
    return true;
}
