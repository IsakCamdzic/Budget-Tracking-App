#ifndef DASHBOARDWIDGET_H
#define DASHBOARDWIDGET_H
#include "transactionmodel.h"
#include <QWidget>
#include <QLabel>
#include <QTableView>
class DashboardWidget : public QWidget
{
    Q_OBJECT
private:
    QLabel *vrijednostPrihoda;
    QLabel *vrijednostRashoda;
    QLabel *vrijednostStanja;
    QTableView *nedavneTransakcije;
    TransactionModel *model;
public:
    explicit DashboardWidget(QWidget *parent = nullptr);
    void osvjeziStanja();
signals:

public slots:
    void osvjeziPrikaz();
};

#endif // DASHBOARDWIDGET_H
