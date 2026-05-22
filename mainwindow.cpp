#include "mainwindow.h"
#include "dodajtransakcijudialog.h"
#include <QWidget>
#include<QHBoxLayout>
#include<QVBoxLayout>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *centralniWidget = new QWidget(this);
    QHBoxLayout *h_layout = new QHBoxLayout(centralniWidget);
    QWidget *sidebar = new QWidget(this);
    QVBoxLayout *v_layout = new QVBoxLayout(sidebar);
    p_dodajTransakciju = new QPushButton("Dodaj transakciju", this);
    p_glavniMeni = new QPushButton("Glavni meni", this);
    p_mjesecniPrikaz = new QPushButton("Mjesečni prikaz", this);
    p_chartPrikaz = new QPushButton("Grafikon", this);
    p_chartKategorija = new QPushButton("Potrosnja po kategoriji", this);
    v_layout->addWidget(p_dodajTransakciju);
    v_layout->addWidget(p_glavniMeni);
    v_layout->addWidget(p_mjesecniPrikaz);
    v_layout->addWidget(p_chartPrikaz);
    v_layout->addWidget(p_chartKategorija);
    h_layout->addWidget(sidebar);

    m_dashboard = new DashboardWidget();
    m_prikaz = new MjesecniPrikaz();
    m_chart = new ChartWidget();
    m_chartKategorija = new ChartKategorija();

    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->addWidget(m_dashboard);
    m_stackedWidget->addWidget(m_prikaz);
    m_stackedWidget->addWidget(m_chart);
    m_stackedWidget->addWidget(m_chartKategorija);
    h_layout->addWidget(m_stackedWidget);

    connect(p_dodajTransakciju, &QPushButton::clicked, this,[this](){
            DodajTransakcijuDialog *dialog = new DodajTransakcijuDialog(this);
            connect(dialog, &DodajTransakcijuDialog::transakcijaDodana, m_prikaz, &MjesecniPrikaz::osvjeziPrikaz);
            connect(dialog, &DodajTransakcijuDialog::transakcijaDodana,
                    m_dashboard, &DashboardWidget::osvjeziPrikaz);
            dialog->exec();});

    connect(p_glavniMeni, &QPushButton::clicked, this, [this](){m_stackedWidget->setCurrentIndex(0);});
    connect(p_mjesecniPrikaz, &QPushButton::clicked, this, [this](){ m_stackedWidget->setCurrentIndex(1);});
    connect(p_chartPrikaz, &QPushButton::clicked, this, [this](){ m_stackedWidget->setCurrentIndex(2);});
    connect(p_chartKategorija, &QPushButton::clicked, this, [this](){m_stackedWidget->setCurrentIndex(3);});
    setCentralWidget(centralniWidget);
}

MainWindow::~MainWindow()
{

}
