#ifndef PATIENTEDITVIEW_H
#define PATIENTEDITVIEW_H

#include <QWidget>
#include <QDataWidgetMapper>
#include "ui_patienteditview.h"

class PatientEditView : public QWidget
{
    Q_OBJECT
public:
    explicit PatientEditView(QWidget *parent = nullptr);
    void setRowNumber(int row);

signals:
    void goPreviousView();

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    Ui::PatientEditView *ui;
    QDataWidgetMapper *mapper = nullptr;
    int rowNumber = 0;
};

#endif // PATIENTEDITVIEW_H
