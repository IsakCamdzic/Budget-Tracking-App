#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include<QBarSet>
#include<QBarSeries>
#include<QChart>
#include<QChartView>
#include<QComboBox>
class ChartWidget : public QWidget
{
    Q_OBJECT
private:
    QBarSet *setPrihod;
    QBarSet *setRashod;
    QComboBox *filterGodina;
    QChartView *chartView;
public:
    explicit ChartWidget(QWidget *parent = nullptr);
    void napraviGrafikon(int godina);
signals:
private slots:
    void osvjeziGrafikon();
};

#endif // CHARTWIDGET_H
