#include "mainwindow.h"
#include "dbmanager.h"
#include<QFile>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/images/app_icon.png"));
    dbManager* db = dbManager::getInstance("C:/Projekti/OOPprojekat/src/bazaPodataka.db");

    if(!db->initialize()){
        qCritical() << "Neuspjela inicijalizacija baze!";
        return 1;
    }

    qDebug() << "Baza uspjesno incijaliziarana";
    MainWindow w;
    w.setWindowTitle("BudgetApp");
    QFile styleFile(":/style/main.qss");
    if(!styleFile.open(QFile::ReadOnly)){
        qWarning() << "Ne mogu otvoriti stylesheet!";
    } else {
        QString style = styleFile.readAll();
        a.setStyleSheet(style);
    }
    w.show();
    return QCoreApplication::exec();
}
