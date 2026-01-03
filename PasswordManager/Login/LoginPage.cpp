#include "LoginPage.h"
#include "ui_LoginPage.h"
#include "controller/AuthController.h"


#include <QMessageBox>

LoginPage::LoginPage(QWidget* parent)
    : QWidget(parent),
    ui(new Ui::LoginPage)
{
    ui->setupUi(this);

    
    connect(ui->btnGoToSignup, &QPushButton::clicked,
        this, &LoginPage::signupRequested);

    connect(ui->btnLogin, &QPushButton::clicked,
        this, &LoginPage::handleLogin);

}

LoginPage::~LoginPage()
{
    delete ui;
}

void LoginPage::handleLogin()
{
    const QString username = ui->leUsername->text().trimmed();
    const QString password = ui->lePassword->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Error",
            "Please enter username and password");
        return;
    }

    AuthController controller;
    QString error;
    int userId = -1;   

    if (!controller.login(username, password, userId, error)) {
        QMessageBox::warning(this, "Login Failed", error);
        return;
    }

    QMessageBox::information(this, "Success",
        "Login successful");

    emit loginSuccess(userId);   
}
void LoginPage::clearFields()
{
    ui->leUsername->clear();
    ui->lePassword->clear();
}
