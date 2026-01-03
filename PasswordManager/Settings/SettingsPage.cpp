#include "SettingsPage.h"
#include "ui_SettingsPage.h"
#include "ManagePasswords/EditPasswordDialog.h"

#include <QMessageBox>
#include <QDebug>

SettingsPage::SettingsPage(QWidget* parent)
    : QWidget(parent),
    ui(new Ui::SettingsPage)
{
    ui->setupUi(this);
    ui->settingsStack->setCurrentIndex(0);

    ui->tblManagePasswords->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tblManagePasswords->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tblManagePasswords->setEditTriggers(QAbstractItemView::NoEditTriggers);
   
    ui->tblManagePasswords->verticalHeader()->setVisible(false);
    ui->tblManagePasswords->setShowGrid(false);
    ui->tblManagePasswords->horizontalHeader()->setStretchLastSection(true);
    ui->tblManagePasswords->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    ui->tblManagePasswords->setFocusPolicy(Qt::NoFocus);
   
    ui->tblManagePasswords->setColumnWidth(0, 180);
    ui->tblManagePasswords->setColumnWidth(1, 160);
    ui->tblManagePasswords->setColumnWidth(2, 140);
    ui->tblManagePasswords->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
   

    connect(ui->btnBackFromSettings, &QPushButton::clicked,
        this, &SettingsPage::backRequested);

    connect(ui->btnSaveUsername, &QPushButton::clicked, this, [this]() {
        emit changeUsernameRequested(ui->leNewUsername->text().trimmed());
        });

    connect(ui->btnChangeUsername, &QPushButton::clicked,
        this, [this]() {
            ui->settingsStack->setCurrentIndex(0);
        });

    connect(ui->btnChangeMasterPassword, &QPushButton::clicked,
        this, [this]() {
            ui->settingsStack->setCurrentIndex(1);
        });

    connect(ui->btnManagePasswords, &QPushButton::clicked,
        this, [this]() {
            ui->settingsStack->setCurrentIndex(2);
        });

    connect(ui->btnSavePassword, &QPushButton::clicked, this, [this]() {
        emit changeMasterPasswordRequested(
            ui->leCurrentPassword->text(),
            ui->leNewPassword->text(),
            ui->leConfirmPassword->text());
        });

    connect(ui->leSearchPasswords, &QLineEdit::textChanged,
        this, &SettingsPage::filterPasswords);

    connect(ui->btnEditPassword, &QPushButton::clicked,
        this, &SettingsPage::onEditPassword);
    connect(ui->btnDeletePassword, &QPushButton::clicked,
        this, &SettingsPage::onDeletePassword);

    connect(ui->tblManagePasswords,
        &QTableWidget::cellClicked,
        this,
        [this](int row, int) {
            ui->tblManagePasswords->selectRow(row);
        });
}

SettingsPage::~SettingsPage()
{
    delete ui;
}

void SettingsPage::setCurrentUsername(const QString& username)
{
    ui->leCurrentUsername->setText(username);
    ui->leNewUsername->clear();
    ui->lblError->clear();
}

void SettingsPage::showPasswordError(const QString& msg)
{
    ui->lblPasswordError->setText(msg);
}

void SettingsPage::clearPasswordFields()
{
    ui->leCurrentPassword->clear();
    ui->leNewPassword->clear();
    ui->leConfirmPassword->clear();
    ui->lblPasswordError->clear();
}

void SettingsPage::clearChangeUsernameFields()
{
    ui->leNewUsername->clear();
}

void SettingsPage::loadManagePasswords(const QList<PasswordItem>& list)
{
    ui->tblManagePasswords->setRowCount(0);

    int row = 0;
    for (const PasswordItem& item : list) {
        ui->tblManagePasswords->insertRow(row);

        QTableWidgetItem* siteItem =
            new QTableWidgetItem(item.site);
        siteItem->setData(Qt::UserRole, item.id);

        ui->tblManagePasswords->setItem(row, 0, siteItem);
        ui->tblManagePasswords->setItem(row, 1,
            new QTableWidgetItem(item.username));
        ui->tblManagePasswords->setItem(row, 2,
            new QTableWidgetItem(item.password));
        ui->tblManagePasswords->setItem(row, 3,
            new QTableWidgetItem(item.note));

        siteItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        ui->tblManagePasswords->item(row, 1)
            ->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        ui->tblManagePasswords->item(row, 2)
            ->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);

        row++;
    }
}

void SettingsPage::filterPasswords(const QString& text)
{
    for (int row = 0; row < ui->tblManagePasswords->rowCount(); ++row) {
        bool match = false;

        for (int col = 0; col < ui->tblManagePasswords->columnCount(); ++col) {
            QTableWidgetItem* item = ui->tblManagePasswords->item(row, col);
            if (item && item->text().contains(text, Qt::CaseInsensitive)) {
                match = true;
                break;
            }
        }
        ui->tblManagePasswords->setRowHidden(row, !match);
    }
}

void SettingsPage::onEditPassword()
{
    int row = ui->tblManagePasswords->currentRow();

    if (row < 0) {
        QMessageBox::warning(this, "Edit Password",
            "Please select a password to edit.");
        return;
    }

    QTableWidgetItem* siteItem = ui->tblManagePasswords->item(row, 0);
    QTableWidgetItem* userItem = ui->tblManagePasswords->item(row, 1);
    QTableWidgetItem* passItem = ui->tblManagePasswords->item(row, 2);
    QTableWidgetItem* noteItem = ui->tblManagePasswords->item(row, 3);

    if (!siteItem || !userItem || !passItem) {
        QMessageBox::warning(this, "Error",
            "Password data is incomplete.");
        return;
    }

    int passwordId = siteItem->data(Qt::UserRole).toInt();

    EditPasswordDialog dlg(this);
    dlg.setData(siteItem->text(),
        userItem->text(),
        passItem->text(),
        noteItem ? noteItem->text() : "");

    if (dlg.exec() == QDialog::Accepted) {
        emit updatePasswordRequested(
            passwordId,
            dlg.site(),
            dlg.username(),
            dlg.password(),
            dlg.notes()
        );
    }
}
void SettingsPage::setManagePasswords(const QList<PasswordItem>& list)
{
    ui->tblManagePasswords->setRowCount(0);

    int row = 0;
    for (const PasswordItem& item : list) {
        ui->tblManagePasswords->insertRow(row);

        QTableWidgetItem* siteItem =
            new QTableWidgetItem(item.site);
        siteItem->setData(Qt::UserRole, item.id);

        ui->tblManagePasswords->setItem(row, 0, siteItem);
        ui->tblManagePasswords->setItem(row, 1,
            new QTableWidgetItem(item.username));
        ui->tblManagePasswords->setItem(row, 2,
            new QTableWidgetItem(item.password));
        ui->tblManagePasswords->setItem(row, 3,
            new QTableWidgetItem(item.note));

        row++;
    }
}
void SettingsPage::onDeletePassword()
{
    int row = ui->tblManagePasswords->currentRow();

    if (row < 0) {
        QMessageBox::warning(this, "Delete",
            "Please select a password first");
        return;
    }

    int passwordId =
        ui->tblManagePasswords->item(row, 0)
        ->data(Qt::UserRole).toInt();

    QMessageBox msg(this);
    msg.setWindowTitle("Confirm Delete");
    msg.setText("Are you sure you want to delete this password?");
    msg.setIcon(QMessageBox::Question);

    QPushButton* yesBtn = msg.addButton("Yes", QMessageBox::YesRole);
    QPushButton* noBtn = msg.addButton("No", QMessageBox::NoRole);

    yesBtn->setStyleSheet(
        "background-color:#dc2626;"
        "color:white;"
        "border-radius:14px;"
        "padding:8px 20px;"
    );

    noBtn->setStyleSheet(
        "background-color:#16a34a;"
        "color:white;"
        "border-radius:14px;"
        "padding:8px 20px;"
    );

    msg.exec();

    if (msg.clickedButton() == yesBtn) {
        emit deletePasswordRequested(passwordId);
    }
}
