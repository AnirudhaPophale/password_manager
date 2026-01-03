#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginPage; }
QT_END_NAMESPACE

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget* parent = nullptr);
    ~LoginPage();
    void clearFields();

signals:
    void loginSuccess(int userId);
    void signupRequested();

private slots:
   void handleLogin();
    

private:
    Ui::LoginPage* ui;
};
