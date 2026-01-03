#include "DashboardPage.h"
#include "ui_DashboardPage.h"

#include <QHeaderView>
#include <QAbstractItemView>
#include "controller/PasswordController.h"
#include <QTableWidgetItem>
#include <QPushButton>
#include <QClipboard>
#include <QApplication>


DashboardPage::DashboardPage(QWidget* parent)
    : QWidget(parent),
    ui(new Ui::DashboardPage)
{
    ui->setupUi(this);

    setupTableLayout();


   
    QHeaderView* header = ui->tblPasswords->horizontalHeader();

    
    header->setSectionResizeMode(0, QHeaderView::Stretch);

   
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);

   
    header->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->tblPasswords->setColumnWidth(2, 180);

    
    header->setSectionResizeMode(3, QHeaderView::Stretch);

    header->setStretchLastSection(true);
    ui->tblPasswords->verticalHeader()->setVisible(false);
    ui->tblPasswords->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tblPasswords->setEditTriggers(QAbstractItemView::NoEditTriggers);

    ui->tblPasswords->setWordWrap(true);
    ui->tblPasswords->verticalHeader()->setSectionResizeMode(
        QHeaderView::ResizeToContents
    );

    connect(ui->btnSettings, &QPushButton::clicked,
        this, &DashboardPage::settingsRequested);
      connect(ui->btnAdd, &QPushButton::clicked,
        this, &DashboardPage::addNewRequested);
      connect(ui->btnLogout, &QPushButton::clicked,
          this, &DashboardPage::logoutRequested);
      connect(ui->leSearch, &QLineEdit::textChanged,
          this, &DashboardPage::filterTable);

}

DashboardPage::~DashboardPage()
{
    delete ui;
}
void DashboardPage::loadPasswords(int userId)

{
    ui->tblPasswords->clearContents();
    ui->tblPasswords->setRowCount(0);

    ui->tblPasswords->setRowCount(0);

    PasswordController controller;
    QList<PasswordItem> passwords = controller.getPasswordsForUser(userId);
    qDebug() << "Passwords count:" << passwords.size();

    for (int i = 0; i < passwords.size(); ++i) {
        ui->tblPasswords->insertRow(i);

        QTableWidgetItem* siteItem =
            new QTableWidgetItem(passwords[i].site);
        siteItem->setTextAlignment(Qt::AlignCenter);
        ui->tblPasswords->setItem(i, 0, siteItem);

        ui->tblPasswords->setItem(i, 1,
            new QTableWidgetItem(passwords[i].username));

       
        QTableWidgetItem* passItem = new QTableWidgetItem("********");
        passItem->setData(Qt::UserRole, passwords[i].password); 
        ui->tblPasswords->setItem(i, 2, passItem);


        ui->tblPasswords->setItem(i, 3,
            new QTableWidgetItem(passwords[i].note));
        QPushButton* btnShow = new QPushButton("👁");
        btnShow->setCheckable(true);
        ui->tblPasswords->setCellWidget(i, 4, btnShow);

        connect(btnShow, &QPushButton::toggled, this,
            [this, i](bool checked) {

                QTableWidgetItem* item = ui->tblPasswords->item(i, 2);
                QString realPassword = item->data(Qt::UserRole).toString();

                item->setText(checked ? realPassword : "********");
            });


        if (btnShow) {
            btnShow->setCheckable(true);

            connect(btnShow, &QPushButton::toggled, this,
                [this, i](bool checked) {

                    QTableWidgetItem* item = ui->tblPasswords->item(i, 2);
                    QString realPassword = item->data(Qt::UserRole).toString();


                    if (checked) {
                        item->setText(realPassword);   
                    }
                    else {
                        item->setText("********");     
                    }
                });
        }
        QPushButton* btnCopy = new QPushButton("📋");
        ui->tblPasswords->setCellWidget(i, 5, btnCopy);

        connect(btnCopy, &QPushButton::clicked, this,
            [this, i]() {

                QTableWidgetItem* item = ui->tblPasswords->item(i, 2);
                QString realPassword = item->data(Qt::UserRole).toString();

                QApplication::clipboard()->setText(realPassword);
            });

        if (btnCopy) {
            connect(btnCopy, &QPushButton::clicked, this,
                [this, i]() {

                    QTableWidgetItem* item = ui->tblPasswords->item(i, 2);
                    QString realPassword = item->data(Qt::UserRole).toString();

                    QApplication::clipboard()->setText(realPassword);
                });
        }

    }
}
void DashboardPage::filterTable(const QString& text)
{
    for (int row = 0; row < ui->tblPasswords->rowCount(); row++) {
        bool match = false;

        for (int col = 0; col < ui->tblPasswords->columnCount(); col++) {
            QTableWidgetItem* item = ui->tblPasswords->item(row, col);
            if (item && item->text().contains(text, Qt::CaseInsensitive)) {
                match = true;
                break;
            }
        }

        ui->tblPasswords->setRowHidden(row, !match);
    }
}
void DashboardPage::setupTableLayout()
{
    auto* table = ui->tblPasswords;
    auto* header = table->horizontalHeader();

    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::Stretch);
    header->setSectionResizeMode(4, QHeaderView::Fixed);
    header->setSectionResizeMode(5, QHeaderView::Fixed);

    table->setColumnWidth(4, 70);
    table->setColumnWidth(5, 70);
}
