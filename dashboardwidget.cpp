#include "dashboardwidget.h"
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QFrame>
#include"dbmanager.h"
DashboardWidget::DashboardWidget(QWidget *parent)
    : QWidget{parent}
{
    QVBoxLayout *glavniLayout = new QVBoxLayout(this);
    QLabel *title = new QLabel("Dashboard");
    QLabel *subTitle = new QLabel("Pregled trenutnog finansijskog stanja");
    glavniLayout->addWidget(title);
    glavniLayout->addWidget(subTitle);

    QHBoxLayout *kartice = new QHBoxLayout();

    QFrame *prihodKartica = new QFrame();
    QVBoxLayout *prihodLayout = new QVBoxLayout();
    prihodKartica->setLayout(prihodLayout);
    QLabel *mjesecniPrihod = new QLabel("Mjesecni prihod");
    vrijednostPrihoda = new QLabel();
    prihodLayout->addWidget(mjesecniPrihod);
    prihodLayout->addWidget(vrijednostPrihoda);
    kartice->addWidget(prihodKartica);


    QFrame *rashodKartica = new QFrame();
    QVBoxLayout *rashodLayout = new QVBoxLayout();
    rashodKartica->setLayout(rashodLayout);
    QLabel *mjesecniRashod = new QLabel("Mjesecni rashod");
    vrijednostRashoda = new QLabel();
    rashodLayout->addWidget(mjesecniRashod);
    rashodLayout->addWidget(vrijednostRashoda);
    kartice->addWidget(rashodKartica);

    QFrame *stanjeKartica = new QFrame();
    QVBoxLayout *stanjeLayout = new QVBoxLayout();
    stanjeKartica->setLayout(stanjeLayout);
    QLabel *mjesecnoStanje = new QLabel("Trenutno stanje");
    vrijednostStanja = new QLabel();
    stanjeLayout->addWidget(mjesecnoStanje);
    stanjeLayout->addWidget(vrijednostStanja);
    kartice->addWidget(stanjeKartica);

    glavniLayout->addLayout(kartice);

    model = new TransactionModel(this);

    nedavneTransakcije = new QTableView();
    nedavneTransakcije->setModel(model);
    nedavneTransakcije->hideColumn(0);
    glavniLayout->addWidget(nedavneTransakcije);
    osvjeziPrikaz();
}

void DashboardWidget::osvjeziStanja()
{
    int mjesec = QDate::currentDate().month();
    int godina = QDate::currentDate().year();
    double prihod = dbManager::getInstance()->getMjesecniPrihod(mjesec, godina);
    double rashod = dbManager::getInstance()->getMjesecniRashod(mjesec, godina);
    double stanje = prihod - rashod;

    vrijednostPrihoda->setText(QString("%1 KM").arg(prihod, 0, 'f', 2));
    vrijednostRashoda->setText(QString("%1 KM").arg(rashod, 0, 'f', 2));
    vrijednostStanja->setText(QString("%1 KM").arg(stanje, 0, 'f', 2));
}

void DashboardWidget::osvjeziPrikaz()
{
    QList<Transakcija> lista = dbManager::getInstance()->getRecentTransakcija(10);
    model->setNedavneTransakcije(lista);
    osvjeziStanja();
}
