#include "mainwindow.h"
#include "dbmanager.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    dbManager* db = dbManager::getInstance("C:/Projekti/OOPprojekat/src/bazaPodataka.db");

    if(!db->initialize()){
        qCritical() << "Neuspjela inicijalizacija baze!";
        return 1;
    }

    qDebug() << "Baza uspjesno incijaliziarana";
    MainWindow w;
    w.show();
    return QCoreApplication::exec();
}
