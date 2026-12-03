#ifndef IDATABASE_H
#define IDATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QItemSelectionModel>

class IDatabase : public QObject
{
    Q_OBJECT
public:
    static IDatabase *getInstance();

    bool initDatabase();
    QString userLogin(const QString &username, const QString &password);

    QSqlTableModel *patientTableModel = nullptr;
    QItemSelectionModel *patientSelection = nullptr;

    bool initPatientModel();
    bool searchPatient(const QString &filter);
    bool deleteCurrentPatient();
    bool submitPatientEdit();
    void revertPatientEdit();
    int addNewPatient();

private:
    explicit IDatabase(QObject *parent = nullptr);
    IDatabase(const IDatabase &) = delete;
    IDatabase &operator=(const IDatabase &) = delete;

    QSqlDatabase db;
};

#endif // IDATABASE_H
