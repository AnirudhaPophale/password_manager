#include "EditPasswordDialog.h"
#include "ui_EditPasswordDialog.h"

EditPasswordDialog::EditPasswordDialog(QWidget* parent)
    : QDialog(parent),
    ui(new Ui::EditPasswordDialog)
{
    ui->setupUi(this);

    connect(ui->btnSave, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->btnCancel, &QPushButton::clicked, this, &QDialog::reject);
}

EditPasswordDialog::~EditPasswordDialog()
{
    delete ui;
}

void EditPasswordDialog::setData(const QString& site,
    const QString& username,
    const QString& password,
    const QString& notes)
{
    ui->leSite->setText(site);
    ui->leUsername->setText(username);
    ui->lePassword->setText(password);
    ui->teNotes->setPlainText(notes);
}

QString EditPasswordDialog::site() const
{
    return ui->leSite->text().trimmed();
}

QString EditPasswordDialog::username() const
{
    return ui->leUsername->text().trimmed();
}

QString EditPasswordDialog::password() const
{
    return ui->lePassword->text();
}

QString EditPasswordDialog::notes() const
{
    return ui->teNotes->toPlainText().trimmed();
}
