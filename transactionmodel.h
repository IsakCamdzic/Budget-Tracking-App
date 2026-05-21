#ifndef TRANSACTIONMODEL_H
#define TRANSACTIONMODEL_H
#include<QAbstractTableModel>
#include "transakcija.h"
#include<QList>
class TransactionModel : public QAbstractTableModel
{
private:
    QList<Transakcija> m_transakcija;
    int m_mjesec;
    int m_godina;

public:
    explicit TransactionModel(QObject *parent = nullptr);

    //Obavezne metode
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    //filter
    void setMjesec(int mjesec, int godina);
    void setNedavneTransakcije(QList<Transakcija> transakcije);
};

#endif // TRANSACTIONMODEL_H
