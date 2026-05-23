#include "dbmanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDebug>
#include <QString>
#include "transakcija.h"

dbManager* dbManager::m_instance = nullptr;
dbManager::dbManager(const QString &dbPath): m_dbPath(dbPath), m_isOpen(false) {
    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_database.setDatabaseName(m_dbPath);
}

dbManager::~dbManager()
{
    if(m_isOpen && m_database.isOpen()){
        m_database.close();
    }
}

dbManager *dbManager::getInstance(const QString &dbPath)
{
    if(m_instance == nullptr) {
        m_instance = new dbManager(dbPath);
    }
    return m_instance;
}

bool dbManager::initialize()
{
    if(!openDatabase()){
        return false;
    }

    if(!createTables()){
        return false;
    }

    return true;
}

bool dbManager::openDatabase(){
    if(m_isOpen) return true;

    if(!m_database.open()){
        qWarning() << "Ne mogu otvoriti bazu: " << m_database.lastError().text();
        return false;
    }
    m_isOpen = true;
    return true;
}


bool dbManager::createTables(){
    QSqlQuery query;

    // 1. Tabela kategorija
    QString createCategoryTable =
        "CREATE TABLE IF NOT EXISTS kategorija ("
        "id_kategorije INTEGER PRIMARY KEY AUTOINCREMENT, "
        "naziv TEXT NOT NULL, "
        "tip TEXT NOT NULL DEFAULT 'Rashod'"
        ");";

    const QStringList kategorije { "Rezije" , "Hrana" , "Automobil" , "Zabava" , "Obrazovanje" , "Shopping" , "Zdravlje" , "Ljubimac", "Ostalo"};

    for(const QString& kat : kategorije){
        query.prepare("INSERT OR IGNORE INTO kategorija (naziv) VALUES (?)");
        query.addBindValue(kat);
        query.exec();
    }

    const QStringList prihodKategorije {"Plata", "Freelance", "Prodaja", "Ostalo"};
    for(const QString& kat : prihodKategorije){
        query.prepare("INSERT OR IGNORE INTO kategorija (naziv, tip) VALUES (?, 'Prihod')");
        query.addBindValue(kat);
        query.exec();
    }

    if (!query.exec(createCategoryTable)) {
        qWarning() << "Ne mogu kreirati tabelu kategorija:" << query.lastError().text();
        return false;
    }

    // 2. Tabela transakcija
    QString createTransactionTable =
        "CREATE TABLE IF NOT EXISTS transakcija ("
        "id_transakcije INTEGER PRIMARY KEY AUTOINCREMENT, "
        "opis TEXT, "
        "iznos REAL NOT NULL, "
        "tip TEXT NOT NULL, "
        "datum TEXT NOT NULL, "
        "id_kategorije INTEGER, "
        "FOREIGN KEY (id_kategorije) REFERENCES kategorija (id_kategorije)"
        ")";

    if (!query.exec(createTransactionTable)) {
        qWarning() << "Ne mogu kreirati tabelu transakcija:" << query.lastError().text();
        return false;
    }

    qDebug() << "Tabele uspješno kreirane (ili već postoje)";
    return true;
}

QString dbManager::tipToString(Transakcija::Tip tip)
{
    switch (tip) {
    case Transakcija::Tip::Prihod:
        return "Prihod";
        break;
    case Transakcija::Tip::Rashod:
        return "Rashod";
        break;
    default:
        return "Nepoznato";
        break;
    }
}

bool dbManager::addTransaction(const Transakcija &t)
{
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena";
        return false;
    }

    if(!t.isValid()){
        qWarning() << "Nevalidna transakcija: " << t.validationErrors().join(", ");
        return false;
    }

    QSqlQuery query;

    query.prepare("INSERT INTO transakcija (iznos, tip, datum, opis, id_kategorije) "
                  "VALUES (:iznos, :tip, :datum, :opis, :id_kategorije)");

    query.bindValue(":iznos", t.getIznos());
    query.bindValue(":tip", tipToString(t.getTip()));
    query.bindValue(":datum", t.getDatum().toString(Qt::ISODate));
    query.bindValue(":opis", t.getOpis());
    query.bindValue(":id_kategorije", t.getIdKategorije());

    if(!query.exec()){
        qDebug() << "Ne mogu dodati transakciju: "<< query.lastError().text();
        return false;
    }

    qDebug() << "Transakcija uspjesno dodata! ID: " << query.lastInsertId().toInt();
    return true;
}

bool dbManager::updateTransaction(const Transakcija &t)
{
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena";
        return false;
    }
    QSqlQuery query;
    query.prepare("UPDATE transakcija SET opis=:opis, iznos=:iznos, tip=:tip, datum=:datum, id_kategorije=:id_kategorije "
                  "WHERE id_transakcije=:id;");

    query.bindValue(":opis", t.getOpis());
    query.bindValue(":iznos", t.getIznos());
    query.bindValue(":tip", tipToString(t.getTip()));
    query.bindValue(":datum", t.getDatum().toString(Qt::ISODate));
    query.bindValue(":id_kategorije", t.getIdKategorije());
    query.bindValue(":id", t.getId());

    if(!query.exec()){
        qDebug() << "Ne mogu izmijeniti transakciju: "<< query.lastError().text();
        return false;
    }
    qDebug() << "Transakcija uspjesno izmijenjena! ID: " << query.numRowsAffected();
    return true;
}

QList<Transakcija> dbManager::getTransactions(int mjesec, int godina)
{
    QList<Transakcija> listaTransakcija;
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return QList<Transakcija>(); // prazna lista = greška ili nema podataka
    }

    QSqlQuery query;

    query.prepare("SELECT id_transakcije, opis, iznos, tip, datum, id_kategorije FROM transakcija "
                  "WHERE strftime('%m', datum) = :mjesec "
                  "AND strftime('%Y', datum) = :godina; ");
    query.bindValue(":mjesec", QString::number(mjesec).rightJustified(2, '0'));
    query.bindValue(":godina", QString::number(godina));

    if(!query.exec()){
        qDebug() << "Ne mogu dohvatit transakcije: "<<query.lastError().text();
        return QList<Transakcija>(); // prazna lista = greška ili nema podataka
    }

    while(query.next()){
        int id = query.value("id_transakcije").toInt();
        QString opis = query.value("opis").toString();
        double iznos = query.value("iznos").toDouble();
        QDate datum = query.value("datum").toDate();
        int id_kategorije = query.value("id_kategorije").toInt();
        QString tipStr = query.value("tip").toString();
        Transakcija::Tip tip = Transakcija::getTipFromString(tipStr);
        QString nazivKategorije = dbManager::getNazivKategorije(id_kategorije);

        Transakcija t(id,opis,iznos,tip,datum,id_kategorije, nazivKategorije);
        listaTransakcija.append(t);
    }


    return listaTransakcija;
}

QString dbManager::getNazivKategorije(int n)
{
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return QString();
    }

    QSqlQuery query;

    query.prepare("SELECT naziv FROM kategorija WHERE id_kategorije = :n");
    query.bindValue(":n", n);

    if(!query.exec()){
        qDebug() << "Ne mogu dohvatit naziv kategorije: "<<query.lastError().text();
        return QString();
    }

    if(!query.next()){
        qDebug() << "Kategorija sa ovim ID-om ne postoji: "<< query.lastError().text();
        return QString();
    }

    QString rezultat = query.value("naziv").toString();

    return rezultat;
}

QList<QPair<int, QString>> dbManager::getKategorija(Transakcija::Tip tip)
{
    QString tipStr = tipToString(tip);
    QList<QPair<int, QString>> listaKategorija;
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return QList<QPair<int, QString>>();
    }
    QSqlQuery query;

    query.prepare("SELECT id_kategorije, naziv FROM kategorija "
                  "WHERE tip = :tip;");
    query.bindValue(":tip", tipStr);
    if(!query.exec()){
        qDebug() << "Greska prilikom dohvata: " <<query.lastError().text();
        return QList<QPair<int, QString>>();
    }
    while(query.next()){
        int id_rezultat = query.value("id_kategorije").toInt();
        QString rezultat = query.value("naziv").toString();
        listaKategorija.append(qMakePair(id_rezultat, rezultat));
    }
    return listaKategorija;
}

double dbManager::getMjesecniPrihod(int mjesec, int godina)
{
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return 0;
    }
    QSqlQuery query;
    query.prepare("SELECT SUM(iznos) FROM transakcija "
                  "WHERE tip = 'Prihod' "
                  "AND strftime('%m', datum) = :mjesec "
                  "AND strftime('%Y', datum) = :godina;");
    query.bindValue(":mjesec", QString::number(mjesec).rightJustified(2,'0'));
    query.bindValue(":godina", QString::number(godina));

    if(!query.exec()){
        qDebug() << "Ne mogu dohvatit sumu: "<<query.lastError().text();
        return 0;
    }
    if(!query.next()){
        qDebug() << "Nema rezultata za ovaj mjesec/godina";
        return 0;
    }

    double sumaPrihoda = query.value(0).toDouble();
    return sumaPrihoda;
}

double dbManager::getMjesecniRashod(int mjesec, int godina)
{
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return 0;
    }
    QSqlQuery query;
    query.prepare("SELECT SUM(iznos) FROM transakcija "
                  "WHERE tip = 'Rashod' "
                  "AND strftime('%m', datum) = :mjesec "
                  "AND strftime('%Y', datum) = :godina;");
    query.bindValue(":mjesec", QString::number(mjesec).rightJustified(2,'0'));
    query.bindValue(":godina", QString::number(godina));

    if(!query.exec()){
        qDebug() << "Ne mogu dohvatit sumu: "<<query.lastError().text();
        return 0;
    }
    if(!query.next()){
        qDebug() << "Nema rezultata za ovaj mjesec/godina";
        return 0;
    }

    double sumaRashoda = query.value(0).toDouble();
    return sumaRashoda;
}

QList<Transakcija> dbManager::getRecentTransakcija(int limit)
{
    QList<Transakcija> listaNedavnihTransakcija;
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return QList<Transakcija>(); // prazna lista = greška ili nema podataka
    }

    QSqlQuery query;

    query.prepare("SELECT opis, iznos, tip, datum, id_kategorije FROM transakcija "
                  "ORDER BY datum DESC "
                  "LIMIT :limit;");

    query.bindValue(":limit", limit);

    if(!query.exec()){
        qDebug() << "Ne mogu dohvatit transakcije: "<<query.lastError().text();
        return QList<Transakcija>(); // prazna lista = greška ili nema podataka
    }

    while (query.next()) {
        QString opis = query.value("opis").toString();
        double iznos = query.value("iznos").toDouble();
        QString tipStr = query.value("tip").toString();
        Transakcija::Tip tip = Transakcija::getTipFromString(tipStr);
        QDate datum = query.value("datum").toDate();
        int id_kategorije = query.value("id_kategorije").toInt();
        QString nazivKategorije = dbManager::getNazivKategorije(id_kategorije);
        Transakcija t(iznos,datum,opis,tip,id_kategorije,nazivKategorije);
        listaNedavnihTransakcija.append(t);
    }
    return listaNedavnihTransakcija;
}

QList<QPair<QString, double>> dbManager::getRashodPoKategoriji(int mjesec, int godina)
{
    QList<QPair<QString, double>> rashodKategorija;
    QList<Transakcija> listaNedavnihTransakcija;
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return QList<QPair<QString, double>>();
    }

    QSqlQuery query;
    query.prepare(" SELECT k.naziv, sum(iznos) "
                  "FROM transakcija t "
                  "JOIN kategorija k ON t.id_kategorije = k.id_kategorije "
                  "WHERE strftime('%m', datum) = :mjesec "
                  "AND strftime('%Y', datum) = :godina "
                  "AND t.tip = 'Rashod' "
                  "GROUP BY k.naziv;");

    query.bindValue(":mjesec", QString::number(mjesec).rightJustified(2,'0'));
    query.bindValue(":godina", QString::number(godina));

    if(!query.exec()){
        qDebug() << "Greska prilikom dohvata: " <<query.lastError().text();
        return QList<QPair<QString, double>>();
    }

    while(query.next()){
        QString kategorija = query.value(0).toString();
        double iznos = query.value(1).toDouble();
        rashodKategorija.append(qMakePair(kategorija,iznos));
    }
    return rashodKategorija;
}

bool dbManager::deleteTransaction(int id)
{
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return false;
    }

    // Provjeri da li transakcija uopšte postoji prije brisanja
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM transakcija WHERE id_transakcije = :id");
    checkQuery.bindValue(":id", id);

    if(!checkQuery.exec() || !checkQuery.next()){
        qDebug() << "Greska pri provjeri postojanja transakcije";
        return false;
    }

    if(checkQuery.value(0).toInt() == 0){
        qDebug() << "Transakcija sa ID" << id << "ne postoji u bazi";
        return false;  // Ne postoji, nema šta brisati
    }

    // Sada briši
    QSqlQuery query;
    query.prepare("DELETE FROM transakcija WHERE id_transakcije = :id");
    query.bindValue(":id", id);

    if(!query.exec()){
        qDebug() << "Greska prilikom brisanja transakcije" << id << ":" << query.lastError().text();
        return false;
    }

    // Opciono: provjeri koliko je redova obrisano
    int rowsAffected = query.numRowsAffected();  // SQLite: vraća broj obrisanih redova
    qDebug() << "Uspjesno obrisano" << rowsAffected << "transakcija";

    return true;
}

Transakcija dbManager::getTransakcijaById(int id)
{
    if(!m_isOpen){
        qWarning() << "Baza nije otvorena!";
        return Transakcija();
    }

    QSqlQuery query;
    query.prepare("SELECT id_transakcije, opis, iznos, tip, datum, id_kategorije FROM transakcija "
                  "WHERE id_transakcije = :id;");
    query.bindValue(":id", id);

    if(!query.exec()){
        qDebug() << "Greska prilikom dohvatanja transakcije" << id << ":" << query.lastError().text();
        return Transakcija();
    }

    if(!query.next()){
        qDebug() << "Transakcija sa ID-om" << id << "nije pronađena";
        return Transakcija();
    }

    int id_transakcije = query.value(0).toInt();
    QString opis = query.value(1).toString();
    double iznos = query.value(2).toDouble();
    QString tipStr = query.value(3).toString();
    Transakcija::Tip tip = Transakcija::getTipFromString(tipStr);
    QDate datum = query.value(4).toDate();
    int id_kategorije = query.value(5).toInt();
    QString nazivKategorije = dbManager::getInstance()->getNazivKategorije(id_kategorije);
    Transakcija t(id_transakcije,opis,iznos,tip,datum,id_kategorije,nazivKategorije);

    return t;
}
