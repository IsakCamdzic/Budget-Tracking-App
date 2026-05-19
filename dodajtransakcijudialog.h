#ifndef DODAJTRANSAKCIJUDIALOG_H
#define DODAJTRANSAKCIJUDIALOG_H
#include <QDialog>
#include <QButtonGroup>
#include<QDoubleSpinBox>
#include<QDateEdit>
#include<QTextEdit>
class DodajTransakcijuDialog : public QDialog
{
    Q_OBJECT
private:
    // Logika grupiranja
    QButtonGroup *m_tipGrupa;
    QButtonGroup *m_kategorijaGrupa;

    // Unos podataka
    QDoubleSpinBox *m_iznos;
    QDateEdit *m_datum;
    QTextEdit *m_opis;

    // Akcija
    QPushButton *p_sacuvaj;
    QPushButton *p_odustani;
public:
    DodajTransakcijuDialog(QWidget *parent = nullptr);
    DodajTransakcijuDialog(QButtonGroup *tipGrupa, QButtonGroup *kategorijaGrupa, QDoubleSpinBox *iznos, QDateEdit *datum, QTextEdit *opis, QPushButton *p_sacuvaj, QPushButton *p_odustani, QWidget *parent = nullptr);

signals:
    void transakcijaDodana();
};

#endif // DODAJTRANSAKCIJUDIALOG_H
