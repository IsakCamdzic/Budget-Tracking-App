#include "dodajtransakcijudialog.h"
#include<QDialog>
#include<QWidget>
#include<QLabel>
#include<QVBoxLayout>
#include<QPushButton.h>
#include<QFormLayout>
DodajTransakcijuDialog::DodajTransakcijuDialog(QWidget *parent) : QDialog(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *naslov = new QLabel("Nova transakcija");

    //Dio za tip transakcije
    QHBoxLayout *h_layout = new QHBoxLayout();
    QLabel *tipTransakcije = new QLabel("TIP TRANSAKCIJE");
    m_tipGrupa = new QButtonGroup();
    QPushButton *prihod = new QPushButton("Prihod");
    QPushButton *rashod = new QPushButton("Rashod");
    h_layout->addWidget(prihod);
    h_layout->addWidget(rashod);
    m_tipGrupa->addButton(prihod);
    m_tipGrupa->addButton(rashod);


    m_iznos = new QDoubleSpinBox();
    m_datum = new QDateEdit();

    QFormLayout *form = new QFormLayout();
    form->addRow("Iznos (KM):",m_iznos);
    form->addRow("Datum:",m_datum);

    QHBoxLayout *h_layoutKategorija = new QHBoxLayout();
    m_kategorijaGrupa = new QButtonGroup();

}
