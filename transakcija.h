#ifndef TRANSAKCIJA_H
#define TRANSAKCIJA_H
#include <QString>
#include <QDate>

class Transakcija
{
public:
    enum class Tip {Prihod, Rashod};

private:
    int m_id;
    double m_iznos;
    QDate m_datum;
    QString m_opis;
    Tip m_tip;
    int m_id_kategorije;
    QString m_nazivKategorije;

public:

    Transakcija(int id,const QString& opis, double iznos, Tip tip,const QDate& datum, int id_kategorije, QString naziv_kategorije);
    Transakcija() : m_id(-1), m_iznos(0.0), m_tip(Tip::Prihod), m_id_kategorije(-1), m_nazivKategorije("Ostalo") {}
    Transakcija(const QString& opis, double iznos, Tip tip,const QDate& datum, int id_kategorije, QString naziv_kategorije);
    Transakcija(double iznos, const QDate &datum, const QString &opis, Tip tip, int id_kategorije, const QString &nazivKategorije);
    //GETTERI
    int getId() const {return m_id;}
    double getIznos() const {return m_iznos;}
    const QDate& getDatum() const {return m_datum;}
    const Tip& getTip() const {return m_tip;}
    const QString& getOpis() const {return m_opis;}
    int getIdKategorije() const {return m_id_kategorije;}
    QString getNazivKategorije() const {return m_nazivKategorije;}

    //VALIDACIJA UNOSA
    bool isValid() const;
    QStringList validationErrors() const;

    //tipToString funkcija
    static Tip getTipFromString(const QString& tipString);
};

#endif // TRANSAKCIJA_H
