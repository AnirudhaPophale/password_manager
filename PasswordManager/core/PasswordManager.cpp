#include "PasswordManager.h"
#include "ui_PasswordManager.h"
#include <QMessageBox>
#include "../Login/LoginPage.h"
#include "../Dashboard/DashboardPage.h"
#include "../Settings/SettingsPage.h"
 #include "../Signup/SignupPage.h"
#include "../AddNew/AddNewPage.h"
#include "controller/PasswordController.h"
#include <QLabel>
#include "core/AppState.h"
#include "core/ipc/IpcServer.h"
#include <QUrl>
PasswordManager::PasswordManager(QWidget* parent)
    : QMainWindow(parent),
    ui(new Ui::PasswordManager)
{
    ui->setupUi(this);

    
    loginPage = new LoginPage(this);
    dashboardPage = new DashboardPage(this);
    settingsPage = new SettingsPage(this);
    signupPage = new SignupPage(this);
    addnewPage = new AddNewPage(this);

   
    ui->stackedWidget->addWidget(loginPage);
    ui->stackedWidget->addWidget(dashboardPage);
    ui->stackedWidget->addWidget(settingsPage);
     ui->stackedWidget->addWidget(signupPage);
     ui->stackedWidget->addWidget(addnewPage);

    ui->stackedWidget->setCurrentWidget(loginPage);

    
    connect(loginPage, &LoginPage::loginSuccess,
        this, &PasswordManager::onLoginSuccess);
    connect(dashboardPage, &DashboardPage::settingsRequested,
        this, &PasswordManager::goToSettings);
    connect(dashboardPage, &DashboardPage::addNewRequested,
        this, &PasswordManager::goToAddNew);

    connect(settingsPage, &SettingsPage::backRequested,
        this, &PasswordManager::goToDashboard);
    connect(signupPage, &SignupPage::signupSuccess,
        this, &PasswordManager::goToLogin);
    connect(addnewPage, &AddNewPage::cancelled,
        this, &PasswordManager::goToDashboard);
    connect(loginPage, &LoginPage::signupRequested,
        this, [this]() {
            ui->stackedWidget->setCurrentWidget(signupPage);
        });
    connect(dashboardPage, &DashboardPage::logoutRequested,
        this, &PasswordManager::handleLogout);
    connect(addnewPage, &AddNewPage::saveRequested,
        this, &PasswordManager::handleAddPassword);
    connect(settingsPage, &SettingsPage::changeUsernameRequested,
        this, &PasswordManager::handleChangeUsername);

    connect(settingsPage, &SettingsPage::changeMasterPasswordRequested,
        this, &PasswordManager::handleChangePassword);

    connect(settingsPage, &SettingsPage::updatePasswordRequested,
        this, &PasswordManager::handleEditPassword);
    connect(settingsPage, &SettingsPage::deletePasswordRequested,
        this, &PasswordManager::handleDeletePassword);





}

PasswordManager::~PasswordManager()
{
    delete ui;
}

void PasswordManager::goToLogin()
{
    ui->stackedWidget->setCurrentWidget(loginPage);
}

void PasswordManager::goToDashboard()
{     
    ui->stackedWidget->setCurrentWidget(dashboardPage);
    dashboardPage->loadPasswords(currentUserId);
    
}

void PasswordManager::goToSettings()
{
    PasswordController controller;
    QString username;

    if (controller.getUsername(currentUserId, username)) {
        settingsPage->setCurrentUsername(username);
    }

    ui->stackedWidget->setCurrentWidget(settingsPage);
    loadManagePasswords();
}
void PasswordManager::goToAddNew()
{
    ui->stackedWidget->setCurrentWidget(addnewPage);
}
void PasswordManager::setCurrentUser(int userId)
{
    currentUserId = userId;

    AppState::currentUserId = userId;

   
}

void PasswordManager::clearCurrentUser()
{
    AppState::currentUserId = -1;
    currentUserId = -1;
   

}
void PasswordManager::handleLogout()
{   

    clearCurrentUser();   
    goToLogin();     
    loginPage->clearFields();
    addnewPage->clearFields();
    
}
void PasswordManager::onLoginSuccess(int userId)
{
    setCurrentUser(userId);
    dashboardPage->loadPasswords(userId);
    goToDashboard();


    static IpcServer* ipcServer = nullptr;

    if (!ipcServer) {
        ipcServer = new IpcServer(this);
        ipcServer->start();
    }

   

}




void PasswordManager::handleAddPassword(const QString& site,
    const QString& username,
    const QString& password,
    const QString& notes)
{
    if (currentUserId == -1) {
        QMessageBox::warning(this, "Error",
            "Please login again");
        goToLogin();
        return;
    }

  

    QString normalizedSite = site.trimmed();

   
    if (normalizedSite.startsWith("http://") ||
        normalizedSite.startsWith("https://")) {

        QUrl url(normalizedSite);
        if (!url.isValid() || url.host().isEmpty()) {
            QMessageBox::warning(this, "Invalid Website",
                "Please enter a valid website (example: google.com)");
            return;
        }

        normalizedSite = url.host().toLower();
    }

   
    if (normalizedSite.startsWith("www.")) {
        normalizedSite = normalizedSite.mid(4);
    }

    
    if (!normalizedSite.contains(".") ||
        normalizedSite.length() < 4) {

        QMessageBox::warning(this, "Invalid Website",
            "Please enter a valid website like:\nexample.com");
        return;
    }

    

    PasswordController controller;
    QString error;

    if (!controller.addPassword(currentUserId,
        normalizedSite,
        username,
        password,
        notes,
        error))
    {
        QMessageBox::warning(this, "Error", error);
        return;
    }

    QMessageBox::information(this, "Success",
        "Password saved successfully");

    dashboardPage->loadPasswords(currentUserId);
    addnewPage->clearFields();
    goToDashboard();
}

void PasswordManager::handleChangePassword(const QString &currentPassword,
                                           const QString &newPassword,
                                           const QString &confirmPassword)
{
    qDebug() << "Current User ID =" << currentUserId;

    if (currentPassword.isEmpty() ||
        newPassword.isEmpty() ||
        confirmPassword.isEmpty()) {
        settingsPage->showPasswordError("All fields are required");
        return;
    }

    if (newPassword != confirmPassword) {
        settingsPage->showPasswordError("Passwords do not match");
        return;
    }

    PasswordController controller;
    QString error;
    

    if (!controller.changeMasterPassword(currentUserId,
                                         currentPassword,
                                         newPassword,
                                         error)) {
      
        settingsPage->showPasswordError(error);
        return;
    }

    QMessageBox::information(this, "Success",
                             "Master password updated successfully");

    settingsPage->clearPasswordFields();
   
    
    clearCurrentUser();
    loginPage->clearFields();
    
    goToLogin();
}
void PasswordManager::handleChangeUsername(const QString& newUsername)
{
    if (newUsername.isEmpty()) {
        settingsPage->showPasswordError("Username cannot be empty");
        return;
    }

    PasswordController controller;
    QString error;

    if (!controller.changeUsername(currentUserId, newUsername, error)) {
        settingsPage->showPasswordError(error);
      

        return;
    }

    QMessageBox::information(this, "Success",
        "Username updated successfully");

    void clearChangeUsernameFields();
    goToDashboard();
}
void PasswordManager::loadManagePasswords()
{
    if (currentUserId <= 0) return;

    PasswordController controller;
    QList<PasswordItem> list =
        controller.getPasswordsForUser(currentUserId);

    settingsPage->setManagePasswords(list);
}

void PasswordManager::handleEditPassword(int id,
    const QString& site,
    const QString& username,
    const QString& password,
    const QString& notes)
{
    PasswordController controller;
    QString error;

    if (!controller.updatePassword(id, site, username, password, notes, error)) {
        QMessageBox::warning(this, "Error", error);
        return;
    }

    loadManagePasswords(); 
}
void PasswordManager::handleDeletePassword(int passwordId)
{
    PasswordController controller;
    QString error;

    if (!controller.deletePassword(passwordId, error)) {
        QMessageBox::warning(this, "Error", error);
        return;
    }

    loadManagePasswords();
}

