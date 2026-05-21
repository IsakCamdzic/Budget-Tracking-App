#include "chartwidget.h"
#include<QBarSet>
#include<QBarSeries>
#include<QChart>
#include<QChartView>
#include<QBarCategoryAxis>
#include<QValueAxis>
#include<QVBoxLayout>
#include<QDate>
#include"dbmanager.h"
ChartWidget::ChartWidget(QWidget *parent)
    : QWidget{parent}
{
    //mora nullptr
    chartView = nullptr;
    QVBoxLayout *glavniLayout = new QVBoxLayout(this);
    filterGodina = new QComboBox();
    int trenutnaGodina = QDate::currentDate().year();
    for(int g = 2020; g <= trenutnaGodina; g++){
        filterGodina->addItem(QString::number(g), g);
    }
    filterGodina->setCurrentIndex(filterGodina->count()-1);
    glavniLayout->addWidget(filterGodina);

    napraviGrafikon(filterGodina->currentData().toInt());
    chartView->resize(750,500);
    glavniLayout->addWidget(chartView);

    connect(filterGodina, &QComboBox::currentIndexChanged, this, &ChartWidget::osvjeziGrafikon);
}

void ChartWidget::napraviGrafikon(int godina)
{
    setPrihod = new QBarSet("Priliv");
    setRashod = new QBarSet("Rashod");
    setPrihod->setColor(QColor(0x10B981));
    setRashod->setColor(QColor(0xF43F5E));

    QStringList mjeseci = {"Jan", "Feb", "Mar", "Apr", "Maj", "Jun",
                           "Jul", "Aug", "Sep", "Okt", "Nov", "Dec"};

    for(int i = 1; i<=12; i++){
        double prihod = dbManager::getInstance()->getMjesecniPrihod(i,godina);
        double rashod = dbManager::getInstance()->getMjesecniRashod(i,godina);
        *setPrihod << prihod;
        *setRashod << rashod;
    }

    QBarSeries *series = new QBarSeries();
    series->append(setPrihod);
    series->append(setRashod);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Pregled kretanja godisnjih sredstava");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(mjeseci);
    chart->addAxis(axisX,Qt::AlignBottom);
    series->attachAxis(axisX);
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Iznos (u KM)");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    if(chartView){
        chartView->setChart(chart);
    } else {
        chartView = new QChartView(chart);
    }
}

void ChartWidget::osvjeziGrafikon()
{
    napraviGrafikon(filterGodina->currentData().toInt());
}
