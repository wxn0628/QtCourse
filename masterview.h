#ifndef MASTERVIEW_H
#define MASTERVIEW_H

#include <QWidget>
#include "ui_masterview.h"

class LoginView;
class WelcomeView;
class DoctorView;
class DepartmentView;
class PatientView;
class PatientEditView;

class MasterView : public QWidget
{
    Q_OBJECT
public:
    explicit MasterView(QWidget *parent = nullptr);
    ~MasterView();

private slots:
    void goLoginView();
    void goWelcomeView();
    void goDoctorView();
    void goDepartmentView();
    void goPatientView();
    void goPatientEditView(int rowNumber);
    void goBack();
    void goLogout();
    void stackedWidgetChanged(int index);

private:
    void pushWidgetToStackView(QWidget *widget);

    Ui::MasterView *ui;
    LoginView *loginView = nullptr;
    WelcomeView *welcomeView = nullptr;
    DoctorView *doctorView = nullptr;
    DepartmentView *departmentView = nullptr;
    PatientView *patientView = nullptr;
    PatientEditView *patientEditView = nullptr;
};

#endif // MASTERVIEW_H
