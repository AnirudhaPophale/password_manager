#include "AddNewPage.h"
#include "ui_AddNewPage.h"
#include <QMessageBox>

AddNewPage::AddNewPage(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::AddNewPage)
{
    ui->setupUi(this);

    connect(ui->btnSave, &QPushButton::clicked,
        this, &AddNewPage::handleSave);

    connect(ui->btnCancel, &QPushButton::clicked,
        this, &AddNewPage::cancelled);
}

AddNewPage::~AddNewPage()
{
    delete ui;
}

void AddNewPage::handleSave()
{
    const QString site = ui->leSite->text().trimmed();
    const QString username = ui->leUsername->text().trimmed();
    const QString password = ui->lePassword->text();
    const QString notes = ui->teNotes->toPlainText();

    if (site.isEmpty() || username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Error",
            "All fields are required");
        return;
    }

    emit saveRequested(site, username, password,notes);
}
void AddNewPage::clearFields()
{
    ui->leUsername->clear();
    ui->lePassword->clear();
    ui->teNotes->clear();
    ui->leSite->clear();
}