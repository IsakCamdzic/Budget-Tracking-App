#include "transakcija.h"
#include<QString>
#include<QDate>

Transakcija::Transakcija(int& id, QString& opis, double& iznos, QString& tip, QDate& datum, int& id_kategorije): m_id(id), m_opis(opis), m_iznos(iznos), m_tip(tip), m_datum(datum), m_id_kategorije(id_kategorije) {}
