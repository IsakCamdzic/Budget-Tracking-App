#include "chartkategorija.h"
#include "dbmanager.h"
#include<QHBoxLayout>
#include<QVBoxLayout>
#include<QDate>
#include<QPieSeries>
#include<QPieSlice>
#include<QLabel>

ChartKategorija::ChartKategorija(QWidget *parent)
    : QWidget{parent}
{
    QVBoxLayout *glavniLayout = new QVBoxLayout(this);
    QHBoxLayout *filterLayout = new QHBoxLayout();

    filterMjesec = new QComboBox();
    QStringList mjeseci = {"Januar", "Februar", "Mart", "April", "Maj", "Juni",
                           "Juli", "August", "Septembar", "Oktobar", "Novembar", "Decembar"};
    for(int i = 0; i < 12; i++){
        filterMjesec->addItem(mjeseci[i], i+1);
    }
    filterMjesec->setCurrentIndex(QDate::currentDate().month() - 1);
    filterLayout->addWidget(filterMjesec);

    filterGodina = new QComboBox();
    int trenutnaGodina = QDate::currentDate().year();
    for(int g = 2020; g <= trenutnaGodina; g++){
        filterGodina->addItem(QString::number(g), g);
    }

    filterGodina->setCurrentIndex(filterGodina->count()-1);
    filterLayout->addWidget(filterGodina);

    glavniLayout->addLayout(filterLayout);

    chartView = nullptr;
    grafikKategorijeLayout = new QHBoxLayout();
    napraviGrafikon(filterMjesec->currentData().toInt(), filterGodina->currentData().toInt());

    glavniLayout->addLayout(grafikKategorijeLayout);

    connect(filterMjesec, &QComboBox::currentIndexChanged, this, &ChartKategorija::osvjeziGrafikon);
    connect(filterGodina, &QComboBox::currentIndexChanged, this, &ChartKategorija::osvjeziGrafikon);
}

void ChartKategorija::napraviGrafikon(int mjesec, int godina)
{

    QMap<QString, QColor> boje = {
        {"Rezije", QColor(0x00E5A3)},
        {"Hrana", QColor(0xFFD23F)},
        {"Automobil", QColor(0x2D9CDB)},
        {"Zabava", QColor(0xBB6BD9)},
        {"Obrazovanje", QColor(0x56CCF2)},
        {"Shopping", QColor(0xEB5757)},
        {"Zdravlje", QColor(0x27AE60)},
        {"Ljubimac", QColor(0xF2994A)},
        {"Ostalo", QColor(0xBDBDBD)}
    };

    if(grafikKategorijeLayout->count() > 1){
        QLayoutItem *item = grafikKategorijeLayout->takeAt(1);
        delete item->widget();
        delete item;
    }
    QPieSeries *series = new QPieSeries();
    series->setHoleSize(0.5);
    QList<QPair<QString,double>> podaci = dbManager::getInstance()->getRashodPoKategoriji(mjesec,godina);
    for(const auto& par : podaci){
        QPieSlice *slice = series->append(par.first, par.second);
        if(boje.contains(par.first)){
            slice->setColor(boje[par.first]);
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Rashodi po kategorijama");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->setBackgroundBrush(QBrush(palette().color(QPalette::Window)));
    chart->setTitleBrush(QBrush(Qt::white));
    chart->legend()->hide();
    if(chartView){
        grafikKategorijeLayout->removeWidget(chartView);
        delete chartView;
    }
    chartView = new QChartView(chart);
    grafikKategorijeLayout->insertWidget(0, chartView);
    chartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    chartView->setMinimumSize(400, 400);

    QWidget *kategorije = new QWidget();
    kategorijaLayout = new QVBoxLayout(kategorije);
    QList<QPieSlice*> slices = series->slices();
    for(QPieSlice *slice : slices){
        QHBoxLayout *red = new QHBoxLayout();

        QLabel *krug = new QLabel();
        krug->setFixedSize(12, 12);
        krug->setStyleSheet(QString("background-color: %1; border-radius: 6px;")
                                .arg(slice->color().name()));

        QLabel *naziv = new QLabel(slice->label());
        QLabel *iznos = new QLabel(QString("%1 KM").arg(slice->value(), 0, 'f', 2));
        QLabel *postotak = new QLabel(QString("%1%").arg(slice->percentage() * 100, 0, 'f', 1));

        red->addWidget(krug);
        red->addWidget(naziv);
        red->addWidget(iznos);
        red->addWidget(postotak);

        kategorijaLayout->addLayout(red);
    }
    grafikKategorijeLayout->addWidget(chartView);
    grafikKategorijeLayout->addWidget(kategorije);

}

void ChartKategorija::osvjeziGrafikon()
{
    napraviGrafikon(filterMjesec->currentData().toInt(), filterGodina->currentData().toInt());
}

