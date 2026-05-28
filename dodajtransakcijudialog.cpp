#include "dodajtransakcijudialog.h"
#include "dbmanager.h"
#include<QApplication>
#include<QDialog>
#include<QWidget>
#include<QLabel>
#include<QVBoxLayout>
#include<QPushButton>
#include<QFormLayout>
#include<QMessageBox>
#include<QGridLayout>
#include<QSoundEffect>

DodajTransakcijuDialog::DodajTransakcijuDialog(QWidget *parent, int id) : QDialog(parent), m_id(id)
{
    setWindowTitle("Dodaj transakciju");
    setFixedSize(500, 600);
    QVBoxLayout *layout = new QVBoxLayout(this);
    naslov = new QLabel("Nova transakcija");
    naslov->setObjectName("naslov");
    layout->addWidget(naslov);

    //Dio za tip transakcije
    QHBoxLayout *h_layout = new QHBoxLayout();
    QLabel *tipTransakcije = new QLabel("TIP TRANSAKCIJE");
    tipTransakcije->setObjectName("tipTransakcije");
    layout->addWidget(tipTransakcije);
    m_tipGrupa = new QButtonGroup(this);
    m_tipGrupa->setExclusive(true);
    QPushButton *prihod = new QPushButton("Prihod");
    prihod->setIcon(QIcon(":/images/income_icon.png"));
    prihod->setObjectName("prihodBtn");
    QPushButton *rashod = new QPushButton("Rashod");
    rashod->setIcon(QIcon(":/images/expense_icon.png"));
    rashod->setObjectName("rashodBtn");
    m_tipGrupa->addButton(prihod);
    m_tipGrupa->addButton(rashod);
    prihod->setCheckable(true);
    rashod->setCheckable(true);
    prihod->setChecked(true);
    h_layout->addWidget(prihod);
    h_layout->addWidget(rashod);

    layout->addLayout(h_layout);

    m_iznos = new QDoubleSpinBox();
    m_iznos->setObjectName("iznosSpin");
    m_iznos->setRange(0.001, 999999.99);
    m_datum = new QDateEdit();
    m_datum->setObjectName("datumEdit");
    m_datum->setCalendarPopup(true);
    m_datum->setDate(QDate::currentDate());

    QHBoxLayout *iznosDatumLayout = new QHBoxLayout();
    QVBoxLayout *iznosLayout = new QVBoxLayout();
    QLabel *iznosLabel = new QLabel("Iznos");
    iznosLabel->setObjectName("iznosLabel");
    iznosLayout->addWidget(iznosLabel);
    iznosLayout->addWidget(m_iznos);
    iznosDatumLayout->addLayout(iznosLayout);

    QVBoxLayout *datumLayout = new QVBoxLayout();
    QLabel *datumLabel = new QLabel("Datum");
    datumLabel->setObjectName("datumLabel");
    datumLayout->addWidget(datumLabel);
    datumLayout->addWidget(m_datum);
    iznosDatumLayout->addLayout(datumLayout);


    layout->addLayout(iznosDatumLayout);

    QGridLayout *gridKategorija = new QGridLayout();
    m_kategorijaGrupa = new QButtonGroup(this);
    m_kategorijaGrupa->setExclusive(true);
    QList<QPair<int, QString>> prihodKategorije = dbManager::getInstance()->getKategorija(Transakcija::Tip::Prihod);
    for(int i = 0; i < prihodKategorije.size(); i++){
        QPushButton *btn = new QPushButton(prihodKategorije[i].second);
        btn->setObjectName("KategorijaButton");
        btn->setProperty("tip", "Prihod");
        m_kategorijaGrupa->addButton(btn, prihodKategorije[i].first);
        btn->setCheckable(true);
        btn->setIcon(QIcon(":/images/" + prihodKategorije[i].second + ".png"));
        btn->setIconSize(QSize(30,30));
        btn->setFixedSize(110,70);

        int row = i/3;
        int col =i % 3;
        gridKategorija->addWidget(btn,row,col);
    }

    QList<QPair<int, QString>> rashodKategorije = dbManager::getInstance()->getKategorija(Transakcija::Tip::Rashod);
    for(int i = 0; i < rashodKategorije.size(); i++){
        QPushButton *btn = new QPushButton(rashodKategorije[i].second);
        btn->setObjectName("KategorijaButton");
        btn->setCheckable(true);
        btn->setProperty("tip", "Rashod");
        btn->setVisible(false);
        btn->setIcon(QIcon(":/images/" + rashodKategorije[i].second + ".png"));
        btn->setIconSize(QSize(30,30));
        btn->setFixedSize(110,70);


        m_kategorijaGrupa->addButton(btn, rashodKategorije[i].first);
        int row = i/3;
        int col =i % 3;
        gridKategorija->addWidget(btn,row,col);
    }
    layout->addLayout(gridKategorija);

    m_opis = new QTextEdit(this);
    m_opis->setObjectName("opisEdit");
    m_opis->setPlaceholderText("Dodajte opis transakcije");
    layout->addWidget(m_opis);

    QHBoxLayout *layout_akcija = new QHBoxLayout();
    p_sacuvaj = new QPushButton("Sacuvaj",this);
    p_sacuvaj->setObjectName("p_sacuvaj");
    p_odustani = new QPushButton("Odustani",this);
    p_odustani->setObjectName("p_odustani");
    p_sacuvaj->setAutoExclusive(false);
    p_odustani->setAutoExclusive(false);
    layout_akcija->addWidget(p_odustani);
    layout_akcija->addWidget(p_sacuvaj);

    layout->addLayout(layout_akcija);

    prihodSound = new QMediaPlayer(this);
    prihodOutput = new QAudioOutput(this);
    prihodSound->setAudioOutput(prihodOutput);
    prihodSound->setSource(QUrl("qrc:/sounds/prihod_sound.wav"));
    prihodOutput->setVolume(0.8);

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
        if(m_id != -1)
        {
            Transakcija stara = dbManager::getInstance()->getTransakcijaById(m_id);

            if(stara.getTip()==Transakcija::Tip::Rashod &&
                stara.getDatum().month()==datum.month() &&
                stara.getDatum().year()==datum.year())
            {
                trenutniRashod -= stara.getIznos();
            }
        }
        if(iznos + trenutniRashod > trenutniPrihod){
            QMessageBox::warning(this, "Nedovoljno sredstava",
                                 "Ne možete unijeti rashod koji premašuje prihode za ovaj mjesec!");
            return;
        }

    }
    if(m_id == -1){
        Transakcija nova (iznos,datum,opis,tip,idKategorije,nazivKategorije);
        dbManager::getInstance()->addTransaction(nova);
    } else {
        Transakcija izmjena(m_id, opis, iznos, tip, datum, idKategorije, nazivKategorije);
        dbManager::getInstance()->updateTransaction(izmjena);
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
    if (tip == Transakcija::Tip::Prihod) {
        prihodSound->play();
        qDebug() << "Media status:" << prihodSound->mediaStatus();
        qDebug() << "Error:" << prihodSound->errorString();
    }


    QString poruka = (m_id == -1) ? "Transakcija je uspješno dodana!" : "Transakcija je uspješno izmijenjena!";
    QMessageBox::information(this, "Uspješno", poruka);
    accept();


}

void DodajTransakcijuDialog::onTipPromijenjen(QAbstractButton* button)
{
    if(!button)
        return;

    QString trenutniTip = button->text();  // "Prihod" ili "Rashod"

    // Samo prikaži/sakrij dugmad prema tipu
    QList<QAbstractButton*> svaDugmad = m_kategorijaGrupa->buttons();
    for(QAbstractButton* btn : svaDugmad){
        btn->setVisible(btn->property("tip").toString() == trenutniTip);
    }

    // Odčekiraj sva dugmad
    for(QAbstractButton *btn : m_kategorijaGrupa->buttons()){
        btn->setChecked(false);
    }
    qDebug() << "Tip promijenjen na:" << button->text();
    qDebug() << "Prihod checked:" << m_tipGrupa->checkedButton();
}