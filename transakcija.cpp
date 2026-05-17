#include "transakcija.h"
#include<QString>
#include<QDate>

Transakcija::Transakcija(int id,const QString &opis, double iznos, Tip tip,const QDate &datum, int id_kategorije): m_id(id), m_opis(opis), m_iznos(iznos), m_tip(tip), m_datum(datum), m_id_kategorije(id_kategorije) {


}

// Setteri
void Transakcija::setId(int id) { m_id = id; }
void Transakcija::setOpis(const QString& opis) { m_opis = opis; }
void Transakcija::setIznos(double iznos) { m_iznos = iznos; }
void Transakcija::setTip(Tip tip) { m_tip = tip; }
void Transakcija::setDatum(const QDate& datum) { m_datum = datum; }
void Transakcija::setKategorija(int kategorija) { m_id_kategorije = kategorija; }

bool Transakcija::isValid() const
{
    //Validacija iznosa
    if(m_iznos <= 0.0)
        return false;

    //Validacija datuma
    if(!m_datum.isValid() || m_datum > QDate::currentDate() || m_datum.year() < 2000)
        return false;

    //Validacija opisa
    if(m_opis.length() > 255)
        return false;

    //Validacija kategorije
    if(m_id_kategorije < 0)
        return false;

    return true;
}

QStringList Transakcija::validationErrors() const
{
    QStringList errors;

    if(m_iznos <= 0.0)
        errors << "Iznos mora biti veci od 0";

    if(!m_datum.isValid())
        errors << "Datum nije validan";
    if(m_datum > QDate::currentDate())
        errors << "Datum ne moze biti u buducnosti";

    if(m_opis.length() > 255)
        errors << "Opis je ogranicen na 255 karaktera!";

    if(m_id_kategorije < 0)
        errors << "Nije izabrana kategorija";
    return errors;
}

static Transakcija::Tip Transakcija::getTipFromString(const QString &tipString)
{
    if (tipString == "Prihod") return Tip::Prihod;
    return Tip::Rashod;

}

