#include "transactionmodel.h"
#include "dbmanager.h"
#include <QDate>
#include <qcolor.h>

TransactionModel::TransactionModel(QObject *parent) : QAbstractTableModel(parent)
{
    m_mjesec = QDate::currentDate().month();
    m_godina = QDate::currentDate().year();
    m_transakcija = dbManager::getInstance()->getTransactions(m_mjesec, m_godina);
}
int TransactionModel::rowCount(const QModelIndex &parent) const
{
    return m_transakcija.size();
}

int TransactionModel::columnCount(const QModelIndex &parent) const
{
    return 6;
}

QVariant TransactionModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
        return QVariant();

    int row = index.row();
    int col = index.column();

    // Zaštita od out-of-range
    if (row < 0 || row >= m_transakcija.size())
        return QVariant();

    const Transakcija& t = m_transakcija[row];

    if (role == Qt::DisplayRole) {
        // Šta se prikazuje u kojoj koloni
        switch (col) {
        case 0: return t.getId();
        case 1: return t.getOpis();
        case 2: return QString::number(t.getIznos(), 'f', 2); // 2 decimale
        case 3: return (t.getTip() == Transakcija::Tip::Prihod) ? "Prihod" : "Rashod";
        case 4: return t.getDatum().toString("dd.MM.yyyy");
        case 5: return t.getNazivKategorije();
        default: return QVariant();
        }
    }

    if(role == Qt::ForegroundRole && index.column()== 3){
        if(t.getTip() == Transakcija::Tip::Prihod){
            return QColor(0x10B981);
        }
        else
            return QColor(0xF43F5E);
    }
    return QVariant();
}

QVariant TransactionModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case 0: return "ID";
        case 1: return "Opis";
        case 2: return "Iznos";
        case 3: return "Tip";
        case 4: return "Datum";
        case 5: return "Kategorija";
        default: return QVariant();
        }
    }

    return QVariant();
}

void TransactionModel::setMjesec(int mjesec, int godina)
{
    m_mjesec = mjesec;
    m_godina = godina;
    m_transakcija = dbManager::getInstance()->getTransactions(m_mjesec, m_godina);
    emit layoutChanged();
}

void TransactionModel::setNedavneTransakcije(QList<Transakcija> transakcije)
{
    m_transakcija = transakcije;
    emit layoutChanged();
}




