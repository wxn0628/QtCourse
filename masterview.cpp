#include "masterview.h"
#include "idatabase.h"
#include "loginview.h"
#include "welcomeview.h"
#include "doctorview.h"
#include "departmentview.h"
#include "patientview.h"
#include "patienteditview.h"

#include <QDebug>
#include <QMessageBox>

MasterView::MasterView(QWidget *parent)
    : QWidget(parent), ui(new Ui::MasterView)
{
    ui->setupUi(this);

    IDatabase *db = IDatabase::getInstance();
    if (!db->initDatabase()) {
        QMessageBox::critical(this, "数据库连接失败",
                              "无法打开 E:/QT/HospitalApp/lab4a.db，请检查数据库文件是否存在。"
                              "登录和患者管理功能暂时不可用。");
    } else {
        db->initPatientModel();
    }

    connect(ui->btBack, &QPushButton::clicked, this, &MasterView::goBack);
    connect(ui->btLogout, &QPushButton::clicked, this, &MasterView::goLogout);
    connect(ui->stackedWidget, &QStackedWidget::currentChanged,
            this, &MasterView::stackedWidgetChanged);

    goLoginView();
}

MasterView::~MasterView()
{
    delete ui;
}

void MasterView::pushWidgetToStackView(QWidget *widget)
{
    ui->stackedWidget->addWidget(widget);
    ui->stackedWidget->setCurrentIndex(ui->stackedWidget->count() - 1);
    ui->labelTitle->setText(widget->windowTitle());
    qDebug() << "push widget:" << widget->windowTitle()
             << "count:" << ui->stackedWidget->count();
}

void MasterView::goLoginView()
{
    LoginView *view = new LoginView(this);
    connect(view, &LoginView::loginSuccess, this, &MasterView::goWelcomeView);
    connect(view, &LoginView::loginFailed, this, [this](const QString &msg) {
        ui->labelTitle->setText(msg);
    });
    loginView = view;
    pushWidgetToStackView(view);
}

void MasterView::goWelcomeView()
{
    WelcomeView *view = new WelcomeView(this);
    connect(view, &WelcomeView::goDoctorView, this, &MasterView::goDoctorView);
    connect(view, &WelcomeView::goDepartmentView, this, &MasterView::goDepartmentView);
    connect(view, &WelcomeView::goPatientView, this, &MasterView::goPatientView);
    welcomeView = view;
    pushWidgetToStackView(view);
}

void MasterView::goDoctorView()
{
    DoctorView *view = new DoctorView(this);
    doctorView = view;
    pushWidgetToStackView(view);
}

void MasterView::goDepartmentView()
{
    DepartmentView *view = new DepartmentView(this);
    departmentView = view;
    pushWidgetToStackView(view);
}

void MasterView::goPatientView()
{
    PatientView *view = new PatientView(this);
    connect(view, &PatientView::goPatientEditView,
            this, &MasterView::goPatientEditView);
    patientView = view;
    pushWidgetToStackView(view);
}

void MasterView::goPatientEditView(int rowNumber)
{
    PatientEditView *view = new PatientEditView(this);
    view->setRowNumber(rowNumber);
    connect(view, &PatientEditView::goPreviousView, this, &MasterView::goBack);
    patientEditView = view;
    pushWidgetToStackView(view);
}

void MasterView::goBack()
{
    int count = ui->stackedWidget->count();
    if (count <= 1)
        return;

    ui->stackedWidget->setCurrentIndex(count - 2);
    QWidget *widget = ui->stackedWidget->widget(count - 1);
    ui->stackedWidget->removeWidget(widget);
    qDebug() << "destroy widget:" << widget->windowTitle();
    delete widget;
    ui->labelTitle->setText(ui->stackedWidget->currentWidget()->windowTitle());
}

void MasterView::goLogout()
{
    goBack();
}

void MasterView::stackedWidgetChanged(int index)
{
    Q_UNUSED(index)
    int count = ui->stackedWidget->count();
    ui->btBack->setVisible(count > 1);
    ui->btBack->setEnabled(count > 1);

    QWidget *current = ui->stackedWidget->currentWidget();
    if (!current)
        return;
    QString title = current->windowTitle();
    ui->labelTitle->setText(title);
    ui->btLogout->setVisible(title == "欢迎使用");
}
