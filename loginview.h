#ifndef LOGINVIEW_H
#define LOGINVIEW_H

#include <QWidget>
#include "ui_loginview.h"

class LoginView : public QWidget
{
    Q_OBJECT
public:
    explicit LoginView(QWidget *parent = nullptr);

signals:
    void loginSuccess();
    void loginFailed(const QString &message);

private slots:
    void onSignInClicked();

private:
    Ui::LoginView *ui;
};

#endif // LOGINVIEW_H
