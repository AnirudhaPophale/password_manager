#include "PasswordController.h"
#include "../database/PasswordRepository.h"

bool PasswordController::addPassword(int userId,
    const QString& site,
    const QString& username,
    const QString& password,
    const QString& notes,
    QString& errorMessage)
{
    if (userId <= 0) {
        errorMessage = "User not logged in";
        return false;
    }

 
    if (site.trimmed().isEmpty() ||
        username.trimmed().isEmpty() ||
        password.isEmpty())
    {
        errorMessage = "All fields are required";
        return false;
    }

    
    PasswordRepository repo;
    if (!repo.addPassword(userId, site, username, password , notes)) {
        errorMessage = "Failed to save password";
        return false;
    }

    return true;
}
QList<PasswordItem> PasswordController::getPasswordsForUser(int userId)
{
    PasswordRepository repo;
    return repo.getPasswordsByUser(userId);
}
bool PasswordController::getUsername(int userId, QString& username)
{
    PasswordRepository repo;
    return repo.getUsernameById(userId, username);
}

bool PasswordController::changeUsername(int userId,
    const QString& newUsername,
    QString& error)
{
    PasswordRepository repo;

    QString currentUsername;
    repo.getUsernameById(userId, currentUsername);

    if (newUsername == currentUsername) {
        error = "New username must be different";
        return false;
    }

    if (repo.usernameExists(newUsername)) {
        error = "Username already exists";
        return false;
    }

    if (!repo.updateUsername(userId, newUsername)) {
        error = "Failed to update username";
        return false;
    }

    return true;
}
bool PasswordController::changeMasterPassword(int userId,
    const QString& currentPassword,
    const QString& newPassword,
    QString& error)
{
    PasswordRepository repo;

    QString storedPassword;
    if (!repo.getUserPassword(userId, storedPassword)) {
        error = "User not found";
        return false;
    }

    
    if (currentPassword != storedPassword) {
        error = "Current password is incorrect";
        return false;
    }

    if (newPassword.length() < 6) {
        error = "Password must be at least 6 characters";
        return false;
    }

    
    if (!repo.updateUserPassword(userId, newPassword)) {
        error = "Failed to update password";
        return false;
    }

    return true;
}
bool PasswordController::updatePassword(int passwordId,
    const QString& site,
    const QString& username,
    const QString& password,
    const QString& note,
    QString& error)
{
    if (passwordId <= 0) {
        error = "Invalid password ID";
        return false;
    }

    if (site.trimmed().isEmpty() ||
        username.trimmed().isEmpty() ||
        password.isEmpty()) {
        error = "All fields are required";
        return false;
    }

    PasswordRepository repo;
    if (!repo.updatePassword(passwordId, site, username, password, note)) {
        error = "Failed to update password";
        return false;
    }

    return true;
}
bool PasswordController::deletePassword(int passwordId, QString& error)
{
    if (passwordId <= 0) {
        error = "Invalid password";
        return false;
    }

    PasswordRepository repo;
    if (!repo.deletePassword(passwordId)) {
        error = "Failed to delete password";
        return false;
    }

    return true;
}
