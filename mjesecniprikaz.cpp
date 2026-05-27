#include "mjesecniprikaz.h"
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QMessageBox>
#include<QLabel>
#include <qheaderview.h>
#include "dbmanager.h"
#include "dodajtransakcijudialog.h"

MjesecniPrikaz::MjesecniPrikaz(QWidget *parent)
    : QWidget{parent}
{
    QVBoxLayout *glavniLayout = new QVBoxLayout(this);
    QHBoxLayout *filterLayout = new QHBoxLayout();
    QLabel *title = new QLabel("Mjesecni Pregled");
    title->setObjectName("Title");
    glavniLayout->addWidget(title);

    QFrame *HintFrame = new QFrame();
    HintFrame->setObjectName("hintFrame");

    QHBoxLayout *hintLayout = new QHBoxLayout(HintFrame);
    hintLayout->setContentsMargins(12, 12, 12, 12);
    hintLayout->setSpacing(10);

    QLabel *hintIcon = new QLabel();
    QPixmap pixmap(":/images/info_icon_tip.png");
    hintIcon->setPixmap(pixmap.scaled(16,16, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QLabel *hintZaBrisanjeiIzmjenu = new QLabel("Desni klik na red - briše transakciju.\nDupli klik - omogućava izmjenu.");
    hintZaBrisanjeiIzmjenu->setObjectName("tip");

    hintLayout->addWidget(hintIcon);
    hintLayout->addWidget(hintZaBrisanjeiIzmjenu);
    hintLayout->addStretch();


    QVBoxLayout *layoutMjesec = new QVBoxLayout();
    QLabel *mjesecNaslov = new QLabel("MJESEC");
    mjesecNaslov->setObjectName("mjesecNaslov");
    layoutMjesec->addWidget(mjesecNaslov);
    m_mjesecFilter = new QComboBox();
    QStringList mjeseci = {"Januar", "Februar", "Mart", "April", "Maj", "Juni",
                           "Juli", "August", "Septembar", "Oktobar", "Novembar", "Decembar"};
    for(int i = 0; i < 12; i++){
        m_mjesecFilter->addItem(mjeseci[i], i+1);
    }
    m_mjesecFilter->setCurrentIndex(QDate::currentDate().month()-1);
    m_mjesecFilter->setObjectName("mjesecFilter");
    layoutMjesec->addWidget(m_mjesecFilter);

    QVBoxLayout *layoutGodina = new QVBoxLayout();
    QLabel *godinaNaslov = new QLabel("GODINA");
    godinaNaslov->setObjectName("godinaNaslov");
    layoutGodina->addWidget(godinaNaslov);
    m_godinaFilter = new QComboBox();
    m_godinaFilter->setObjectName("godinaFilter");
    int trenutnaGodina = QDate::currentDate().year();
    for(int g = 2020; g <= trenutnaGodina; g++){
        m_godinaFilter->addItem(QString::number(g), g);
    }
    m_godinaFilter->setCurrentIndex(m_godinaFilter->count()-1);
    layoutGodina->addWidget(m_godinaFilter);

    filterLayout->addLayout(layoutMjesec);
    filterLayout->addLayout(layoutGodina);
    filterLayout->addWidget(HintFrame);
    glavniLayout->addLayout(filterLayout);

    QFrame *mjesecnaTabelaKontejner = new QFrame();
    mjesecnaTabelaKontejner->setObjectName("MjesecnaTabelaKontejner");
    QVBoxLayout *kontejnerLayout = new QVBoxLayout(mjesecnaTabelaKontejner);
    kontejnerLayout->setContentsMargins(0,0,0,0);
    m_model = new TransactionModel(this);
    m_tabela = new QTableView(this);
    m_tabela->setObjectName("TransactionTable");
    m_tabela->setModel(m_model);
    m_tabela->hideColumn(0);
    m_tabela->setContextMenuPolicy(Qt::CustomContextMenu);
    m_tabela->setAlternatingRowColors(true);
    m_tabela->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tabela->setEditTriggers(QAbstractItemView::NoEditTriggers);
    QHeaderView *header = m_tabela->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::Stretch);
    header->setDefaultAlignment(Qt::AlignCenter);
    m_tabela->verticalHeader()->setVisible(false);
    m_tabela->setShowGrid(false);
    m_tabela->verticalHeader()->setDefaultSectionSize(45);
    connect(m_tabela, &QTableView::customContextMenuRequested,
            this, &MjesecniPrikaz::onTableRightClick);
    glavniLayout->addWidget(m_tabela);

    QFrame *stanjeFrame = new QFrame();
    stanjeFrame->setObjectName("stanjeFrame");
    QHBoxLayout *layoutStanja = new QHBoxLayout(stanjeFrame);
    layoutStanja->setSpacing(20);
    layoutStanja->setContentsMargins(20,16,20,16);
    m_ukupniMjesecniPrihod = new QLabel();
    m_ukupniMjesecniRashod = new QLabel();
    m_raspolozivoStanje = new QLabel();
    m_ukupniMjesecniPrihod->setObjectName("prihodLabel");
    m_ukupniMjesecniRashod->setObjectName("rashodLabel");
    m_raspolozivoStanje->setObjectName("stanjeLabel");
    layoutStanja->addWidget(m_ukupniMjesecniPrihod);
    layoutStanja->addWidget(m_ukupniMjesecniRashod);
    layoutStanja->addWidget(m_raspolozivoStanje);
    glavniLayout->addWidget(stanjeFrame);
    connect(m_mjesecFilter, &QComboBox::currentIndexChanged, this, &MjesecniPrikaz::osvjeziPrikaz);
    connect(m_godinaFilter, &QComboBox::currentIndexChanged, this, &MjesecniPrikaz::osvjeziPrikaz);
    connect(m_tabela, &QTableView::doubleClicked, this, &MjesecniPrikaz::onDuplikiKlik);
    osvjeziStanje();
}

void MjesecniPrikaz::osvjeziStanje()
{
    int mjesec = m_mjesecFilter->currentData().toInt();
    int godina = m_godinaFilter->currentData().toInt();
    double prihod = dbManager::getInstance()->getMjesecniPrihod(mjesec,godina);
    double rashod = dbManager::getInstance()->getMjesecniRashod(mjesec,godina);
    double raspolozivoStanje = prihod - rashod;
    m_ukupniMjesecniPrihod->setText(QString("Prihod: %1 KM").arg(prihod, 0, 'f', 2));

    m_ukupniMjesecniRashod->setText(QString("Rashod: %1 KM").arg(rashod, 0, 'f', 2));
    m_raspolozivoStanje->setText(QString("Stanje: %1 KM").arg(raspolozivoStanje, 0, 'f', 2));
}

void MjesecniPrikaz::osvjeziPrikaz()
{
    int mjesec = m_mjesecFilter->currentData().toInt();
    int godina = m_godinaFilter->currentData().toInt();
    m_model->setMjesec(mjesec,godina);
    osvjeziStanje();
}

void MjesecniPrikaz::onTableRightClick(const QPoint &pos)
{
    QModelIndex index = m_tabela->indexAt(pos);
    if(!index.isValid()) return;

    int row = index.row();
    int transactionId = m_model->data(m_model->index(row, 0)).toInt();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Potvrda brisanja",
        "Da li ste sigurni da želite obrisati ovu transakciju?",
        QMessageBox::Yes | QMessageBox::No
        );

    if(reply == QMessageBox::Yes) {
        if(dbManager::getInstance()->deleteTransaction(transactionId)) {
            osvjeziPrikaz();  // Osvježi tabelu i stanje
        } else {
            QMessageBox::warning(this, "Greška", "Nije moguće obrisati transakciju!");
        }
    }
}

void MjesecniPrikaz::onDuplikiKlik(const QModelIndex &index)
{

    int id = m_model->data(m_model->index(index.row(), 0)).toInt();
    DodajTransakcijuDialog *dialog = new DodajTransakcijuDialog(this, id);
    connect(dialog, &DodajTransakcijuDialog::transakcijaDodana,
        this, &MjesecniPrikaz::osvjeziPrikaz);
    dialog->exec();

}
