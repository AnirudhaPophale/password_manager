#pragma once
#include <QWidget>
#include "../core/PasswordItem.h"

QT_BEGIN_NAMESPACE
namespace Ui { class SettingsPage; }
QT_END_NAMESPACE

class SettingsPage : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPage(QWidget* parent = nullptr);
    ~SettingsPage();

    void setCurrentUsername(const QString& username);
    void showPasswordError(const QString& msg);
    void clearPasswordFields();
    void clearChangeUsernameFields();

    void setManagePasswords(const QList<PasswordItem>& list);
    void loadManagePasswords(const QList<PasswordItem>& list);

signals:
    void backRequested();

    void changeUsernameRequested(const QString& newUsername);

    void changeMasterPasswordRequested(
        const QString& currentPassword,
        const QString& newPassword,
        const QString& confirmPassword
    );

    void updatePasswordRequested(
        int passwordId,
        const QString& site,
        const QString& username,
        const QString& password,
        const QString& note
    );

    void deletePasswordRequested(int passwordId);
   

private slots:
    void filterPasswords(const QString& text);
    void onEditPassword();
    void onDeletePassword();
private:
    Ui::SettingsPage* ui;
};
