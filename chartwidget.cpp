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
    filterGodina->setObjectName("filterGodina");
    glavniLayout->addWidget(filterGodina);

    napraviGrafikon(filterGodina->currentData().toInt());
    chartView->resize(750,500);
    glavniLayout->addWidget(chartView);

    connect(filterGodina, &QComboBox::currentIndexChanged, this, &ChartWidget::osvjeziGrafikon);
}

void ChartWidget::napraviGrafikon(int godina)
{
    setPrihod = new QBarSet("Prihod");
    setRashod = new QBarSet("Rashod");
    setPrihod->setColor(QColor(0x00E5A3));
    setRashod->setColor(QColor(0xEB5757));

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
    series->setBarWidth(0.8);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Pregled kretanja godisnjih sredstava");
    chart->setTitleFont(QFont("Inter",16, QFont::Bold));
    chart->setTitleBrush(QBrush(QColor(0xFFFFFF)));
    chart->setBackgroundBrush(Qt::NoBrush);
    chart->setContentsMargins(10,10,10,10);
    chart->setAnimationOptions(QChart::SeriesAnimations);
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(mjeseci);
    axisX->setLabelsColor(QColor(0x94A3B8));
    axisX->setGridLineColor(QColor(0x1E293B));
    axisX->setLineVisible(false);
    chart->addAxis(axisX,Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Iznos (u KM)");
    axisY->setTitleBrush(QBrush(QColor(0x94A3B8)));
    axisY->setLabelsColor(QColor(0x94A3B8));
    axisY->setGridLineColor(QColor(0x1E293B));
    axisY->setLabelFormat("%.0f");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setAlignment(Qt::AlignTop);
    chart->legend()->setLabelColor(QColor(0xE2E8F0));
    chart->legend()->setMarkerShape(QLegend::MarkerShapeRectangle);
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
