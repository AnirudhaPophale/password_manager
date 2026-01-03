#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class DashboardPage; }
QT_END_NAMESPACE

class DashboardPage : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardPage(QWidget* parent = nullptr);
    ~DashboardPage();
    void loadPasswords(int userId);

signals:
    void settingsRequested();
     void addNewRequested();
     void logoutRequested();

private slots:
  
    void filterTable(const QString& text);
    void setupTableLayout();
private:
    Ui::DashboardPage* ui;
};
