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

signals:
    void transakcijaDodana();
private slots:
    void onSacuvaj();
    void onTipPromijenjen(QAbstractButton* button);
};

#endif // DODAJTRANSAKCIJUDIALOG_H
