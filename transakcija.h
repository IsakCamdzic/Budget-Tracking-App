#ifndef TRANSAKCIJA_H
#define TRANSAKCIJA_H
#include <QString>
#include <QDate>

class Transakcija
{
private:
    int m_id;
    double m_iznos;
    QDate m_datum;
    QString m_opis;
    QString m_tip;
    int m_id_kategorije;

public:
    Transakcija(int& id, QString& opis, double& iznos, QString& tip, QDate& datum, int& id_kategorije);

    //GETTERI
    int getId() const {return m_id;}
    double getIznos() const {return m_iznos;}
    const QDate& getDatum() const {return m_datum;}
    const QString& getTip() const {return m_tip;}
    const QString& getOpis() const {return m_opis;}
    int getIdKategorije() const {return m_id_kategorije;}

};

#endif // TRANSAKCIJA_H
