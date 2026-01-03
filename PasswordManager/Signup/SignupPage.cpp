#include "SignupPage.h"
#include "ui_SignupPage.h"
#include "controller/AuthController.h"

#include <QMessageBox>

SignupPage::SignupPage(QWidget* parent)
    : QWidget(parent),
    ui(new Ui::SignupPage)
{
    ui->setupUi(this);

    
    connect(ui->btnCreateAccount, &QPushButton::clicked,
        this, &SignupPage::handleSignup);

  
    connect(ui->btnBackToLogin, &QPushButton::clicked,
        this, &SignupPage::signupSuccess);
}

SignupPage::~SignupPage()
{
    delete ui;
}

void SignupPage::handleSignup()

{
    const QString email = ui->leEmail->text().trimmed();
    const QString username = ui->leSignupUsername->text().trimmed();
    const QString pass = ui->leSignupPassword->text();
    const QString confirm = ui->leSignupConfirm->text();
    
    if (email.isEmpty() || username.isEmpty() ||
        pass.isEmpty() || confirm.isEmpty())
    {
        QMessageBox::warning(this, "Error",
            "Please fill all required fields.");
        return;
    }

    if (pass != confirm)
    {
        QMessageBox::warning(this, "Error",
            "Passwords do not match.");
        return;
    }

    if (pass.length() < 6)
    {
        QMessageBox::warning(this, "Error",
            "Password must be at least 6 characters long.");
        return;
    }

   

   
    AuthController controller;
    QString error;

    bool success = controller.signup(username, email, pass, error);

    if (!success) {
        QMessageBox::warning(this, "Signup Failed", error);
        return;
    }

    
    QMessageBox::information(this, "Success",
        "Account created successfully!");

    emit signupSuccess();
}
