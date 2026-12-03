#ifndef DEPARTMENTVIEW_H
#define DEPARTMENTVIEW_H

#include <QWidget>
#include "ui_departmentview.h"

class DepartmentView : public QWidget
{
    Q_OBJECT
public:
    explicit DepartmentView(QWidget *parent = nullptr);

private:
    Ui::DepartmentView *ui;
};

#endif // DEPARTMENTVIEW_H
