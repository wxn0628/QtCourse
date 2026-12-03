#include "loginview.h"
#include "idatabase.h"

LoginView::LoginView(QWidget *parent)
    : QWidget(parent), ui(new Ui::LoginView)
{
    ui->setupUi(this);
    connect(ui->btSignIn, &QPushButton::clicked, this, &LoginView::onSignInClicked);
    connect(ui->btSignUp, &QPushButton::clicked, this, [this]() {
        ui->labelTip->setText("注册功能暂未开放");
    });
}

void LoginView::onSignInClicked()
{
    QString username = ui->inputUserName->text().trimmed();
    QString password = ui->inputUserPassword->text();

    if (username.isEmpty() || password.isEmpty()) {
        ui->labelTip->setText("请输入用户名和密码");
        emit loginFailed("请输入用户名和密码");
        return;
    }

    QString status = IDatabase::getInstance()->userLogin(username, password);
    if (status == "loginOK") {
        ui->labelTip->setText("登录成功");
        emit loginSuccess();
    } else {
        ui->labelTip->setText(status);
        emit loginFailed(status);
    }
}
