#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "chartwidget.h"
#include "dashboardwidget.h"
#include "dodajtransakcijudialog.h"
#include "mjesecniprikaz.h"
#include "chartkategorija.h"
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    QStackedWidget *m_stackedWidget;

    //Ekrani
    DashboardWidget *m_dashboard;
    MjesecniPrikaz *m_prikaz;
    ChartWidget *m_chart;
    ChartKategorija *m_chartKategorija;

    QPushButton *p_dodajTransakciju;
    QPushButton *p_mjesecniPrikaz;
    QPushButton *p_chartPrikaz;
    QPushButton *p_glavniMeni;
    QPushButton *p_chartKategorija;

    DodajTransakcijuDialog *m_addDialog;
};
#endif // MAINWINDOW_H
