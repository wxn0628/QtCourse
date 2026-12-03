#include "patientview.h"
#include "idatabase.h"

#include <QMessageBox>
#include <QModelIndex>

PatientView::PatientView(QWidget *parent)
    : QWidget(parent), ui(new Ui::PatientView)
{
    ui->setupUi(this);

    IDatabase *db = IDatabase::getInstance();
    ui->tableView->setModel(db->patientTableModel);
    ui->tableView->setSelectionModel(db->patientSelection);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    connect(ui->btSearch, &QPushButton::clicked, this, &PatientView::onSearchClicked);
    connect(ui->btAdd, &QPushButton::clicked, this, &PatientView::onAddClicked);
    connect(ui->btDelete, &QPushButton::clicked, this, &PatientView::onDeleteClicked);
    connect(ui->btEdit, &QPushButton::clicked, this, &PatientView::onEditClicked);
}

void PatientView::onSearchClicked()
{
    QString keyword = ui->inputSearch->text().trimmed();
    QString filter = keyword.isEmpty()
            ? QString()
            : QString("name like '%%1%'").arg(keyword);
    IDatabase::getInstance()->searchPatient(filter);
}

void PatientView::onAddClicked()
{
    int row = IDatabase::getInstance()->addNewPatient();
    if (row < 0) {
        QMessageBox::warning(this, "添加失败", "无法在患者表中追加记录");
        return;
    }
    emit goPatientEditView(row);
}

void PatientView::onDeleteClicked()
{
    IDatabase *db = IDatabase::getInstance();
    QModelIndex index = db->patientSelection->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, "删除", "请先选中要删除的患者");
        return;
    }
    QString name = db->patientTableModel->index(index.row(), 1).data().toString();
    QMessageBox::StandardButton answer = QMessageBox::question(
                this, "删除确认",
                QString("确定要删除患者“%1”吗？此操作不可撤销。").arg(name),
                QMessageBox::Yes | QMessageBox::No);
    if (answer == QMessageBox::Yes)
        db->deleteCurrentPatient();
}

void PatientView::onEditClicked()
{
    QModelIndex index = IDatabase::getInstance()->patientSelection->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, "修改", "请先选中要修改的患者");
        return;
    }
    emit goPatientEditView(index.row());
}
