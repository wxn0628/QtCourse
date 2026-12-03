#ifndef DOCTORVIEW_H
#define DOCTORVIEW_H

#include <QWidget>
#include "ui_doctorview.h"

class DoctorView : public QWidget
{
    Q_OBJECT
public:
    explicit DoctorView(QWidget *parent = nullptr);

private:
    Ui::DoctorView *ui;
};

#endif // DOCTORVIEW_H
