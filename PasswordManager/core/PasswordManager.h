#pragma once
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class PasswordManager; }
QT_END_NAMESPACE

class LoginPage;
class DashboardPage;
class SettingsPage;
class SignupPage;
class AddNewPage;

class PasswordManager : public QMainWindow
{
    Q_OBJECT

public:
    explicit PasswordManager(QWidget* parent = nullptr);
    ~PasswordManager();

    void setCurrentUser(int userId);
    void clearCurrentUser();

private slots:
    void goToLogin();
    void goToDashboard();
    void goToSettings();
    void goToAddNew();
    void onLoginSuccess(int userId);
    void handleLogout();
    void loadManagePasswords();
    void handleEditPassword(int id,
        const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes);

    void handleAddPassword(const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes);
    void handleChangeUsername(const QString& newUsername);
    void handleChangePassword(const QString& currentPassword,
        const QString& newPassword,
        const QString& confirmPassword);
    void handleDeletePassword(int userId);
   

private:
    Ui::PasswordManager* ui;
    int currentUserId = -1;

    LoginPage* loginPage;
    DashboardPage* dashboardPage;
    SettingsPage* settingsPage;
    SignupPage* signupPage;
    AddNewPage* addnewPage;
};
