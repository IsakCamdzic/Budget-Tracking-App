#include "chartkategorija.h"
#include<QHBoxLayout>
#include<QVBoxLayout>
#include<QDate>
ChartKategorija::ChartKategorija(QWidget *parent)
    : QWidget{parent}
{
    QVBoxLayout *glavniLayout = new QVBoxLayout(this);
    QHBoxLayout *filterLayout = new QHBoxLayout();

    filterMjesec = new QComboBox();
    filterMjesec->setCurrentIndex(QDate::currentDate().month() - 1);
    filterLayout->addWidget(filterMjesec);

    filterGodina = new QComboBox();
    filterGodina->setCurrentIndex(QDate::currentDate().year()-1);
    filterLayout->addWidget(filterGodina);

    glavniLayout->addLayout(filterLayout);

}
