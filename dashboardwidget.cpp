#include "dashboardwidget.h"
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QFrame>
#include<QHeaderView>
#include"dbmanager.h"
DashboardWidget::DashboardWidget(QWidget *parent)
    : QWidget{parent}
{
    QVBoxLayout *glavniLayout = new QVBoxLayout(this);
    glavniLayout->setSpacing(20);
    glavniLayout->setContentsMargins(24, 24, 24, 24);


    QLabel *title = new QLabel("Dashboard");
    title->setObjectName("Title");

    QLabel *subTitle = new QLabel("Pregled trenutnog finansijskog stanja");
    subTitle->setObjectName("SubTitle");
    glavniLayout->addWidget(title);
    glavniLayout->addWidget(subTitle);

    QHBoxLayout *kartice = new QHBoxLayout();

    //PRIHOD KARTICA
    QFrame *prihodKartica = new QFrame();
    prihodKartica->setObjectName("IncomeCard");
    prihodKartica->setFixedHeight(120);


    QHBoxLayout *mainCardLayout = new QHBoxLayout(prihodKartica);
    mainCardLayout->setContentsMargins(16, 16, 16, 16);

    QVBoxLayout *textLayout = new QVBoxLayout();
    textLayout->setSpacing(4);

    QLabel *mjesecniPrihod = new QLabel("MJESEČNI PRIHOD");
    mjesecniPrihod->setObjectName("CardLabel");

    vrijednostPrihoda = new QLabel();
    vrijednostPrihoda->setObjectName("IncomeValue");

    textLayout->addWidget(mjesecniPrihod);
    textLayout->addWidget(vrijednostPrihoda);
    textLayout->addStretch();

    QLabel *iconLabel = new QLabel();
    iconLabel->setObjectName("CardIcon");
    iconLabel->setFixedSize(48, 48);
    iconLabel->setPixmap(QPixmap(":/images/income_icon.png").scaled(48,48, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    // Dodavanje u glavni layout
    mainCardLayout->addLayout(textLayout);
    mainCardLayout->addStretch();
    mainCardLayout->addWidget(iconLabel);

    kartice->addWidget(prihodKartica);


    // RASHOD KARTICA
    QFrame *rashodKartica = new QFrame();
    rashodKartica->setObjectName("ExpenseCard");
    rashodKartica->setFixedHeight(120);

    QHBoxLayout *mainCardLayoutRashod = new QHBoxLayout(rashodKartica);
    mainCardLayoutRashod->setContentsMargins(16, 16, 16, 16);

    QVBoxLayout *textLayoutRashod = new QVBoxLayout();
    textLayoutRashod->setSpacing(4);

    QLabel *mjesecniRashod = new QLabel("MJESEČNI RASHOD");
    mjesecniRashod->setObjectName("CardLabel");

    vrijednostRashoda = new QLabel();
    vrijednostRashoda->setObjectName("ExpenseValue");

    textLayoutRashod->addWidget(mjesecniRashod);
    textLayoutRashod->addWidget(vrijednostRashoda);
    textLayoutRashod->addStretch();

    QLabel *iconLabelRashod = new QLabel();
    iconLabelRashod->setObjectName("CardIcon");
    iconLabelRashod->setFixedSize(48, 48);
    QPixmap pixmapRashod(":/images/expense_icon.png");
    iconLabelRashod->setPixmap(pixmapRashod.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconLabelRashod->setScaledContents(true);

    // Dodavanje u glavni layout
    mainCardLayoutRashod->addLayout(textLayoutRashod);
    mainCardLayoutRashod->addStretch();
    mainCardLayoutRashod->addWidget(iconLabelRashod);

    kartice->addWidget(rashodKartica);


    // STANJE KARTICA
    QFrame *stanjeKartica = new QFrame();
    stanjeKartica->setObjectName("BalanceCard");
    stanjeKartica->setFixedHeight(120);

    QHBoxLayout *mainCardLayoutStanje = new QHBoxLayout(stanjeKartica);
    mainCardLayoutStanje->setContentsMargins(16, 16, 16, 16);

    QVBoxLayout *textLayoutStanje = new QVBoxLayout();
    textLayoutStanje->setSpacing(4);

    QLabel *mjesecnoStanje = new QLabel("TRENUTNO STANJE");
    mjesecnoStanje->setObjectName("CardLabel");

    vrijednostStanja = new QLabel();
    vrijednostStanja->setObjectName("BalanceValue");

    textLayoutStanje->addWidget(mjesecnoStanje);
    textLayoutStanje->addWidget(vrijednostStanja);
    textLayoutStanje->addStretch();

    QLabel *iconLabelStanje = new QLabel();
    iconLabelStanje->setObjectName("CardIcon");
    iconLabelStanje->setFixedSize(48, 48);
    QPixmap pixmapStanje(":/images/balance_icon.png");
    iconLabelStanje->setPixmap(pixmapStanje.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconLabelStanje->setScaledContents(true);

    // Dodavanje u glavni layout
    mainCardLayoutStanje->addLayout(textLayoutStanje);
    mainCardLayoutStanje->addStretch();
    mainCardLayoutStanje->addWidget(iconLabelStanje);

    kartice->addWidget(stanjeKartica);
    glavniLayout->addLayout(kartice);

    model = new TransactionModel(this);

    QFrame *tableContainer = new QFrame();
    tableContainer->setObjectName("TransactionsContainer");
    QVBoxLayout *containerLayout = new QVBoxLayout(tableContainer);
    containerLayout->setContentsMargins(0, 0, 0, 0);
    nedavneTransakcije = new QTableView();
    nedavneTransakcije->setModel(model);
    nedavneTransakcije->hideColumn(0);
    nedavneTransakcije->setObjectName("TransactionTable");
    nedavneTransakcije->setAlternatingRowColors(true);
    nedavneTransakcije->setSelectionBehavior(QAbstractItemView::SelectRows);
    nedavneTransakcije->setEditTriggers(QAbstractItemView::NoEditTriggers);
    QHeaderView *header = nedavneTransakcije->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::Stretch);
    header->setDefaultAlignment(Qt::AlignCenter);
    nedavneTransakcije->verticalHeader()->setVisible(false);
    nedavneTransakcije->setShowGrid(false);
    nedavneTransakcije->verticalHeader()->setDefaultSectionSize(45);
    containerLayout->addWidget(nedavneTransakcije);
    glavniLayout->addWidget(tableContainer);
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
