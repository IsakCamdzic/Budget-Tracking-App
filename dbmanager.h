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
public:
    // Konstruktor
    dbManager(const QString &dbPath);

    //Destruktor
    ~dbManager();

    bool initialize(); //Otvara bazu i kreira tabele

    bool isOpen() const {return m_isOpen;}

private:
    QSqlDatabase m_database;
    QString m_dbPath;
    bool m_isOpen;

    bool openDatabase();
    bool createTables();
    bool addTransaction(const Transakcija& t);
};

#endif // DBMANAGER_H
