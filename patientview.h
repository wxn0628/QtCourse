#ifndef PATIENTVIEW_H
#define PATIENTVIEW_H

#include <QWidget>
#include "ui_patientview.h"

class PatientView : public QWidget
{
    Q_OBJECT
public:
    explicit PatientView(QWidget *parent = nullptr);

signals:
    void goPatientEditView(int rowNumber);

private slots:
    void onSearchClicked();
    void onAddClicked();
    void onDeleteClicked();
    void onEditClicked();

private:
    Ui::PatientView *ui;
};

#endif // PATIENTVIEW_H
