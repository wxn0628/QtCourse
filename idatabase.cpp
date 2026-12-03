#include "idatabase.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QUuid>

IDatabase::IDatabase(QObject *parent) : QObject(parent)
{
}

IDatabase *IDatabase::getInstance()
{
    static IDatabase *instance = new IDatabase();
    return instance;
}

bool IDatabase::initDatabase()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    const QString path = "E:/QT/HospitalApp/lab4a.db";

    if (!QFile::exists(path)) {
        qWarning() << "Database file not found:" << path;
        return false;
    }

    db.setDatabaseName(path);
    if (!db.open()) {
        qWarning() << "Open database failed:" << db.lastError().text();
        return false;
    }
    qDebug() << "Open database is OK";
    return true;
}

QString IDatabase::userLogin(const QString &username, const QString &password)
{
    QSqlQuery query(db);
    query.prepare("SELECT username, password FROM user WHERE username = ?");
    query.addBindValue(username);

    if (!query.exec()) {
        qWarning() << "Login query failed:" << query.lastError().text();
        return "database error";
    }

    if (!query.next())
        return "No such user";

    if (query.value("password").toString() != password)
        return "Wrong password";

    return "loginOK";
}

bool IDatabase::initPatientModel()
{
    patientTableModel = new QSqlTableModel(this, db);
    patientTableModel->setTable("patient");
    patientTableModel->setSort(0, Qt::AscendingOrder);

    if (!patientTableModel->select()) {
        qWarning() << "Init patient model failed:" << patientTableModel->lastError().text();
        return false;
    }

    patientSelection = new QItemSelectionModel(patientTableModel);
    return true;
}

bool IDatabase::searchPatient(const QString &filter)
{
    if (!patientTableModel)
        return false;
    patientTableModel->setFilter(filter);
    return patientTableModel->select();
}

bool IDatabase::deleteCurrentPatient()
{
    if (!patientSelection || !patientTableModel)
        return false;
    QModelIndex index = patientSelection->currentIndex();
    if (!index.isValid())
        return false;

    bool ok = patientTableModel->removeRow(index.row());
    if (ok)
        ok = patientTableModel->submitAll();
    patientTableModel->select();
    return ok;
}

bool IDatabase::submitPatientEdit()
{
    if (!patientTableModel)
        return false;
    bool ok = patientTableModel->submitAll();
    patientTableModel->select();
    return ok;
}

void IDatabase::revertPatientEdit()
{
    if (!patientTableModel)
        return;
    patientTableModel->revertAll();
    patientTableModel->select();
}

int IDatabase::addNewPatient()
{
    int row = patientTableModel->rowCount();
    if (!patientTableModel->insertRow(row)) {
        qWarning() << "Insert row failed:" << patientTableModel->lastError().text();
        return -1;
    }

    QSqlRecord record = patientTableModel->record(row);
    record.setValue("ID", QUuid::createUuid().toString(QUuid::WithoutBraces));
    record.setValue("createdTimeStamp",
                    QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    patientTableModel->setRecord(row, record);
    patientTableModel->submitAll();

    return patientTableModel->index(row, 0).row();
}
