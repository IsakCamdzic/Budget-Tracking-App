#ifndef CHARTKATEGORIJA_H
#define CHARTKATEGORIJA_H

#include <QWidget>
#include<QBarSet>
#include<QBarSeries>
#include<QChart>
#include<QChartView>
#include<QComboBox>

class ChartKategorija : public QWidget
{
    Q_OBJECT
private:
    QComboBox *filterMjesec;
    QComboBox *filterGodina;
    QBarSet *rashodKategorija;
    QChartView *chartView;
public:
    explicit ChartKategorija(QWidget *parent = nullptr);
    void napraviGrafikon(int mjesec,int godina);
private slots:
    void osjveziGrafikon();
};

#endif // CHARTKATEGORIJA_H
