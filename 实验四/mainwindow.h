#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ChatServer;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_startStopButton_clicked();
    void showLog(const QString &message);

private:
    Ui::MainWindow *ui;
    ChatServer *m_chatServer = nullptr;
};

#endif // MAINWINDOW_H
