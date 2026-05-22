#ifndef CHARTKATEGORIJA_H
#define CHARTKATEGORIJA_H

#include <QWidget>
#include<QPieSeries>
#include<QChart>
#include<QChartView>
#include<QComboBox>
#include<QVBoxLayout>
class ChartKategorija : public QWidget
{
    Q_OBJECT
private:
    QComboBox *filterMjesec;
    QComboBox *filterGodina;
    QChartView *chartView;
    QVBoxLayout *kategorijaLayout;
    QHBoxLayout *grafikKategorijeLayout;
public:
    explicit ChartKategorija(QWidget *parent = nullptr);
    void napraviGrafikon(int mjesec,int godina);
private slots:
    void osvjeziGrafikon();
};

#endif // CHARTKATEGORIJA_H
