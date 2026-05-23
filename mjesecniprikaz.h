#ifndef MJESECNIPRIKAZ_H
#define MJESECNIPRIKAZ_H

#include <QWidget>
#include<QTableView>
#include "transactionmodel.h"
#include<QComboBox>
#include<QLabel>
class MjesecniPrikaz : public QWidget
{
    Q_OBJECT
private:
    QTableView *m_tabela;
    TransactionModel *m_model;
    QComboBox *m_mjesecFilter;
    QComboBox *m_godinaFilter;
    QLabel *m_ukupniMjesecniPrihod;
    QLabel *m_ukupniMjesecniRashod;
    QLabel *m_raspolozivoStanje;
public:
    explicit MjesecniPrikaz(QWidget *parent = nullptr);
    void osvjeziStanje();
signals:

public slots:
    void osvjeziPrikaz();
    void onTableRightClick(const QPoint &pos);
    void onDuplikiKlik(const QModelIndex &index);
};

#endif // MJESECNIPRIKAZ_H
