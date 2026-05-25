#include "mainwindow.h"
#include "dodajtransakcijudialog.h"
#include <QWidget>
#include<QHBoxLayout>
#include<QVBoxLayout>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setFixedSize(1280, 720);
    QWidget *centralniWidget = new QWidget(this);
    QHBoxLayout *h_layout = new QHBoxLayout(centralniWidget);
    QWidget *sidebar = new QWidget(this);
    sidebar->setFixedWidth(240);
    sidebar->setObjectName("sidebar");
    QVBoxLayout *v_layout = new QVBoxLayout(sidebar);
    v_layout->setSpacing(4);
    v_layout->setContentsMargins(12,8,16,8);
    v_layout->setAlignment(Qt::AlignTop);
    p_dodajTransakciju = new QPushButton("Dodaj transakciju", this);
    p_dodajTransakciju->setIcon(QIcon(":/images/add_transaction.png"));
    p_dodajTransakciju->setIconSize(QSize(20,20));
    p_dodajTransakciju->setObjectName("dodajTransakcijuBtn");
    p_glavniMeni = new QPushButton("Glavni meni", this);
    p_glavniMeni->setIcon(QIcon(":/images/dashboard_icon.png"));
    p_glavniMeni->setIconSize(QSize(20,20));
    p_mjesecniPrikaz = new QPushButton("Mjesečni prikaz", this);
    p_mjesecniPrikaz->setIcon(QIcon(":/images/monthly_overview_icon.png"));
    p_mjesecniPrikaz->setIconSize(QSize(20,20));
    p_chartPrikaz = new QPushButton("Grafikon", this);
    p_chartPrikaz->setIcon(QIcon(":/images/line_chart_icon.png"));
    p_chartPrikaz->setIconSize(QSize(20,20));
    p_chartKategorija = new QPushButton("Potrosnja po kategoriji", this);
    p_chartKategorija->setIcon(QIcon(":/images/pie_chart_icon.png"));
    p_chartKategorija->setIconSize(QSize(20,20));

    QButtonGroup *sidebarGroup = new QButtonGroup(this);
    sidebarGroup->setExclusive(true);

    sidebarGroup->addButton(p_glavniMeni);
    sidebarGroup->addButton(p_mjesecniPrikaz);
    sidebarGroup->addButton(p_chartPrikaz);
    sidebarGroup->addButton(p_chartKategorija);

    QList<QPushButton*> sidebarButtons = {p_glavniMeni, p_mjesecniPrikaz, p_chartPrikaz, p_chartKategorija};
    for (auto btn : sidebarButtons) {
        btn->setObjectName("SidebarTab");
        btn->setCheckable(true);
    }
    p_glavniMeni->setChecked(true);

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

    connect(p_glavniMeni, &QPushButton::clicked, this, [this](){
        m_stackedWidget->setCurrentIndex(0);
        p_glavniMeni->setChecked(true);
    });
    connect(p_mjesecniPrikaz, &QPushButton::clicked, this, [this](){
        m_stackedWidget->setCurrentIndex(1);
        p_mjesecniPrikaz->setChecked(true);
    });
    connect(p_chartPrikaz, &QPushButton::clicked, this, [this](){
        m_stackedWidget->setCurrentIndex(2);
        p_chartPrikaz->setChecked(true);
    });
    connect(p_chartKategorija, &QPushButton::clicked, this, [this](){
        m_stackedWidget->setCurrentIndex(3);
        p_chartKategorija->setChecked(true);
    });
    setCentralWidget(centralniWidget);
}

MainWindow::~MainWindow()
{

}
