#include "dodajtransakcijudialog.h"
#include "dbmanager.h"
#include<QDialog>
#include<QWidget>
#include<QLabel>
#include<QVBoxLayout>
#include<QPushButton>
#include<QFormLayout>
#include<QMessageBox>
DodajTransakcijuDialog::DodajTransakcijuDialog(QWidget *parent, int id) : QDialog(parent), m_id(id)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    naslov = new QLabel("Nova transakcija");
    layout->addWidget(naslov);

    //Dio za tip transakcije
    QHBoxLayout *h_layout = new QHBoxLayout();
    QLabel *tipTransakcije = new QLabel("TIP TRANSAKCIJE");
    layout->addWidget(tipTransakcije);
    m_tipGrupa = new QButtonGroup();
    QPushButton *prihod = new QPushButton("Prihod");
    QPushButton *rashod = new QPushButton("Rashod");
    prihod->setCheckable(true);
    rashod->setCheckable(true);
    prihod->setChecked(true);
    h_layout->addWidget(prihod);
    h_layout->addWidget(rashod);
    m_tipGrupa->addButton(prihod);
    m_tipGrupa->addButton(rashod);
    layout->addLayout(h_layout);

    m_iznos = new QDoubleSpinBox();
    m_iznos->setRange(0.001, 999999.99);
    m_datum = new QDateEdit();
    m_datum->setCalendarPopup(true);
    m_datum->setDate(QDate::currentDate());

    QHBoxLayout *iznosDatumLayout = new QHBoxLayout();
    QVBoxLayout *iznosLayout = new QVBoxLayout();
    QLabel *iznosLabel = new QLabel("Iznos");
    iznosLayout->addWidget(iznosLabel);
    iznosLayout->addWidget(m_iznos);
    iznosDatumLayout->addLayout(iznosLayout);

    QVBoxLayout *datumLayout = new QVBoxLayout();
    QLabel *datumLabel = new QLabel("Datum");
    datumLayout->addWidget(datumLabel);
    datumLayout->addWidget(m_datum);
    iznosDatumLayout->addLayout(datumLayout);


    layout->addLayout(iznosDatumLayout);

    QHBoxLayout *h_layoutKategorija = new QHBoxLayout();
    m_kategorijaGrupa = new QButtonGroup();
    QList<QPair<int, QString>> prihodKategorije = dbManager::getInstance()->getKategorija(Transakcija::Tip::Prihod);
    for(int i = 0; i < prihodKategorije.size(); i++){
        QPushButton *btn = new QPushButton(prihodKategorije[i].second);
        btn->setCheckable(true);
        btn->setProperty("tip", "Prihod");
        m_kategorijaGrupa->addButton(btn, prihodKategorije[i].first);
        h_layoutKategorija->addWidget(btn);
    }

    QList<QPair<int, QString>> rashodKategorije = dbManager::getInstance()->getKategorija(Transakcija::Tip::Rashod);
    for(int i = 0; i < rashodKategorije.size(); i++){
        QPushButton *btn = new QPushButton(rashodKategorije[i].second);
        btn->setCheckable(true);
        btn->setProperty("tip", "Rashod");  // Spremi za koji tip je dugme
        btn->setVisible(false);  // Sakrij rashod dugmad na početku
        m_kategorijaGrupa->addButton(btn, rashodKategorije[i].first);
        h_layoutKategorija->addWidget(btn);
    }
    layout->addLayout(h_layoutKategorija);

    m_opis = new QTextEdit(this);
    m_opis->setPlaceholderText("Dodajte opis transakcije");
    layout->addWidget(m_opis);

    QHBoxLayout *layout_akcija = new QHBoxLayout();
    p_sacuvaj = new QPushButton("Sacuvaj",this);
    p_odustani = new QPushButton("Odustani",this);
    layout_akcija->addWidget(p_odustani);
    layout_akcija->addWidget(p_sacuvaj);

    layout->addLayout(layout_akcija);
    connect(m_tipGrupa, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),
            this, &DodajTransakcijuDialog::onTipPromijenjen);
    connect(p_sacuvaj, &QPushButton::clicked, this, &DodajTransakcijuDialog::onSacuvaj);
    connect(p_odustani, &QPushButton::clicked, this, &QDialog::reject);


    if(m_id != -1){
        naslov->setText("Izmijeni transakciju");
        setWindowTitle("Izmijeni transakciju");
        Transakcija t = dbManager::getInstance()->getTransakcijaById(m_id);
        m_iznos->setValue(t.getIznos());
        m_datum->setDate(t.getDatum());
        m_opis->setPlainText(t.getOpis());
        QString tipStr = dbManager::tipToString(t.getTip());
        for(QAbstractButton *btn : m_tipGrupa->buttons()){
            if(btn->text() == tipStr){
                btn->setChecked(true);
                break;
            }
        }
        onTipPromijenjen(m_tipGrupa->checkedButton());
        for(QAbstractButton *btn : m_kategorijaGrupa->buttons()){
            if(m_kategorijaGrupa->id(btn) == t.getIdKategorije()){
                btn->setChecked(true);
                break;
            }
        }
    }
}

void DodajTransakcijuDialog::onSacuvaj(){
    double iznos = m_iznos->value();
    QDate datum = m_datum->date();
    QString opis = m_opis->toPlainText();
    QPushButton *checkedButton = qobject_cast<QPushButton*>(m_tipGrupa->checkedButton());
    if(!checkedButton){
        QMessageBox::warning(this,"Greska", "Molimo odaberite tip transakcije!");
        return;
    }
    QString tipStr = checkedButton->text();
    Transakcija::Tip tip = Transakcija::getTipFromString(tipStr);
    QPushButton *checkedKategorija = qobject_cast<QPushButton*>(m_kategorijaGrupa->checkedButton());
    if(!checkedKategorija){
        QMessageBox::warning(this, "Greska","Molimo odaberite kategoriju transakcije!");
        return;
    }
    QString nazivKategorije = checkedKategorija->text();
    int idKategorije = m_kategorijaGrupa->checkedId();
    if(tip == Transakcija::Tip::Rashod){
        double trenutniRashod = dbManager::getInstance()->getMjesecniRashod(datum.month(), datum.year());
        double trenutniPrihod = dbManager::getInstance()->getMjesecniPrihod(datum.month(), datum.year());
        if(iznos + trenutniRashod > trenutniPrihod){
            QMessageBox::warning(this, "Nedovoljno sredstava",
                                 "Ne možete unijeti rashod koji premašuje prihode za ovaj mjesec!");
            return;
        }

    }
    Transakcija t(iznos,datum,opis,tip,idKategorije,nazivKategorije);
    if(m_id == -1){
        dbManager::getInstance()->addTransaction(t);
    } else {
        Transakcija t(m_id, opis, iznos, tip, datum, idKategorije, nazivKategorije);
        dbManager::getInstance()->updateTransaction(t);
    }
    emit transakcijaDodana();

    double prihod = dbManager::getInstance()->getMjesecniPrihod(datum.month(), datum.year());
    double rashod = dbManager::getInstance()->getMjesecniRashod(datum.month(), datum.year());
    double stanje = prihod - rashod;
    if(stanje <= 200.0){
        QMessageBox::warning(this, "Upozorenje",
                             QString("Pažnja! Ostalo vam je samo %1 KM za ovaj mjesec.")
                                 .arg(stanje, 0, 'f', 2));
    }

    QString poruka = (m_id == -1) ? "Transakcija je uspješno dodana!" : "Transakcija je uspješno izmijenjena!";
    QMessageBox::information(this, "Uspješno", poruka);
    accept();


}

void DodajTransakcijuDialog::onTipPromijenjen(QAbstractButton* button)
{
    QString trenutniTip = button->text();  // "Prihod" ili "Rashod"

    // Samo prikaži/sakrij dugmad prema tipu
    QList<QAbstractButton*> svaDugmad = m_kategorijaGrupa->buttons();
    for(QAbstractButton* btn : svaDugmad){
        btn->setVisible(btn->property("tip").toString() == trenutniTip);
    }

    // Odčekiraj sva dugmad
    if(m_kategorijaGrupa->checkedButton()){
        m_kategorijaGrupa->checkedButton()->setChecked(false);
    }
}