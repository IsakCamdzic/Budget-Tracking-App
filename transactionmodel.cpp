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
        case 1: return (t.getTip() == Transakcija::Tip::Prihod) ? "Prihod" : "Rashod";
        case 2: return t.getDatum().toString("dd.MM.yyyy");
        case 3: return t.getOpis();
        case 4: return t.getNazivKategorije();
        case 5: return QString::number(t.getIznos(), 'f', 2);
        default: return QVariant();
        }
    }

    if(role == Qt::ForegroundRole && index.column()== 1){
        if(t.getTip() == Transakcija::Tip::Prihod){
            return QColor(0x00E5A3);
        }
        else
            return QColor(0xEB5757);
    }

    if(role == Qt::ForegroundRole && index.column()== 5){
        if(t.getTip() == Transakcija::Tip::Prihod){
            return QColor(0x00E5A3);
        }
        else
            return QColor(0xEB5757);
    }
    if (role == Qt::TextAlignmentRole) {
        if (col == 5)
            return QVariant(Qt::AlignVCenter | Qt::AlignRight);
        return QVariant(Qt::AlignVCenter | Qt::AlignHCenter);
    }

    return QVariant();
}

QVariant TransactionModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case 0: return "ID";
        case 1: return "STATUS";
        case 2: return "DATUM";
        case 3: return "OPIS";
        case 4: return "KATEGORIJA";
        case 5: return "IZNOS";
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




