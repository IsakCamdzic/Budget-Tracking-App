#ifndef DODAJTRANSAKCIJUDIALOG_H
#define DODAJTRANSAKCIJUDIALOG_H
#include <QDialog>
#include <QButtonGroup>
#include<QDoubleSpinBox>
#include<QDateEdit>
#include<QTextEdit>
#include<QLabel>
#include <QMediaPlayer>
#include <QAudioOutput>
class DodajTransakcijuDialog : public QDialog
{
    Q_OBJECT
private:
    int m_id;
    QLabel *naslov;
    // Logika grupiranja
    QButtonGroup *m_tipGrupa;
    QButtonGroup *m_kategorijaGrupa;

    // Unos podataka
    QDoubleSpinBox *m_iznos;
    QDateEdit *m_datum;
    QTextEdit *m_opis;

    //Zvuk
    QMediaPlayer *prihodSound;
    QAudioOutput *prihodOutput;

    // Akcija
    QPushButton *p_sacuvaj;
    QPushButton *p_odustani;
public:
    DodajTransakcijuDialog(QWidget *parent = nullptr, int id = -1);

signals:
    void transakcijaDodana();
private slots:
    void onSacuvaj();
    void onTipPromijenjen(QAbstractButton* button);
};

#endif // DODAJTRANSAKCIJUDIALOG_H
