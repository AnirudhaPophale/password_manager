#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class AddNewPage; }
QT_END_NAMESPACE

class AddNewPage : public QWidget
{
    Q_OBJECT

public:
    explicit AddNewPage(QWidget* parent = nullptr);
    ~AddNewPage();
    void clearFields();
signals:
    void saveRequested(const QString& site,
        const QString& username,
        const QString& password,
        const QString& notes);

    void cancelled();

private slots:
    void handleSave();

private:
    Ui::AddNewPage* ui;
};
