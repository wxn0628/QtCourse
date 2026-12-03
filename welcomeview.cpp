#include "welcomeview.h"

WelcomeView::WelcomeView(QWidget *parent)
    : QWidget(parent), ui(new Ui::WelcomeView)
{
    ui->setupUi(this);
    connect(ui->btDepartmentManage, &QPushButton::clicked, this, &WelcomeView::goDepartmentView);
    connect(ui->btDoctorManage, &QPushButton::clicked, this, &WelcomeView::goDoctorView);
    connect(ui->btPatientManage, &QPushButton::clicked, this, &WelcomeView::goPatientView);
}
