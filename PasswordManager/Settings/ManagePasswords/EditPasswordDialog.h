#pragma once
#include <QDialog>

namespace Ui {
    class EditPasswordDialog;
}

class EditPasswordDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditPasswordDialog(QWidget* parent = nullptr);
    ~EditPasswordDialog();

    void setData(const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes);

    QString site() const;
    QString username() const;
    QString password() const;
    QString notes() const;

private:
    Ui::EditPasswordDialog* ui;
};
