#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class SignupPage; }
QT_END_NAMESPACE

class SignupPage : public QWidget
{
    Q_OBJECT

public:
    explicit SignupPage(QWidget* parent = nullptr);
    ~SignupPage();

signals:
    void signupSuccess();
    

private slots:
    void handleSignup();   

private:
    Ui::SignupPage* ui;
};
