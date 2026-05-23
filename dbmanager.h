#ifndef DBMANAGER_H
#define DBMANAGER_H
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDebug>
#include "transakcija.h"

class dbManager
{
private:
    static dbManager* m_instance;
    dbManager(const QString &dbPath);
    QSqlDatabase m_database;
    QString m_dbPath;
    bool m_isOpen;

    bool openDatabase();
    bool createTables();

public:
    //Destruktor
    ~dbManager();

    static dbManager* getInstance(const QString &dbPath = "");
    bool initialize(); //Otvara bazu i kreira tabele
    bool isOpen() const {return m_isOpen;}
    bool addTransaction(const Transakcija& t);
    QList<Transakcija> getTransactions(int mjesec, int godina);
    QString getNazivKategorije(int n);
    QList<QPair<int, QString>> getKategorija(Transakcija::Tip tip);
    double getMjesecniPrihod(int mjesec, int godina);
    double getMjesecniRashod(int mjesec, int godina);
    QList<Transakcija> getRecentTransakcija(int limit);
    QList<QPair<QString, double>> getRashodPoKategoriji(int mjesec, int godina);
    bool deleteTransaction(int n);
    Transakcija getTransakcijaById(int id);
    static QString tipToString(Transakcija::Tip tip);
    bool updateTransaction(const Transakcija& t);
};

#endif // DBMANAGER_H
