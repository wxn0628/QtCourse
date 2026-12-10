#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "chatserver.h"

#include <QHostAddress>
#include <QMessageBox>
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), m_chatServer(new ChatServer(this))
{
    ui->setupUi(this);
    setWindowTitle(QStringLiteral("多人聊天室 — 服务器"));
    resize(620, 480);
    ui->startStopButton->setText(QStringLiteral("启动服务器"));
    ui->logEdit->setReadOnly(true);
    connect(m_chatServer, &ChatServer::logMessage, this, &MainWindow::showLog);
    setStyleSheet(QStringLiteral(
        "QMainWindow{background:#f3f6f8;}"
        "QGroupBox{font-weight:bold;color:#37474f;}"
        "QPlainTextEdit{background:white;border:1px solid #cfd8dc;border-radius:4px;"
        "font-size:13px;padding:6px;}"
        "QPushButton{background:#1aa06d;color:white;border-radius:4px;"
        "padding:8px 18px;font-size:13px;min-width:110px;}"
        "QPushButton:hover{background:#15875c;}"
    ));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::showLog(const QString &message)
{
    const QString time = QTime::currentTime().toString(QStringLiteral("hh:mm:ss"));
    ui->logEdit->appendPlainText(QStringLiteral("[%1] %2").arg(time, message));
}

void MainWindow::on_startStopButton_clicked()
{
    if (m_chatServer->isListening()) {
        m_chatServer->stopServer();
        ui->startStopButton->setText(QStringLiteral("启动服务器"));
        showLog(QStringLiteral("服务器已停止。"));
    } else {
        if (m_chatServer->listen(QHostAddress::AnyIPv4, 1967)) {
            ui->startStopButton->setText(QStringLiteral("停止服务器"));
            showLog(QStringLiteral("服务器已启动，监听端口 1967。"));
        } else {
            QMessageBox::warning(this, QStringLiteral("启动失败"),
                                 m_chatServer->errorString());
        }
    }
}
