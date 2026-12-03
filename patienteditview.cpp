#include "patienteditview.h"
#include "idatabase.h"

#include <QMessageBox>

PatientEditView::PatientEditView(QWidget *parent)
    : QWidget(parent), ui(new Ui::PatientEditView)
{
    ui->setupUi(this);

    mapper = new QDataWidgetMapper(this);
    mapper->setModel(IDatabase::getInstance()->patientTableModel);
    mapper->setSubmitPolicy(QDataWidgetMapper::AutoSubmit);
    mapper->addMapping(ui->dbEditID, 0);
    mapper->addMapping(ui->dbEditName, 1);
    mapper->addMapping(ui->dbComboSex, 2);
    mapper->addMapping(ui->dbDateEditDOB, 3);
    mapper->addMapping(ui->dbEditIDcard, 4);
    mapper->addMapping(ui->dbEditHeight, 5);
    mapper->addMapping(ui->dbEditWeight, 6);
    mapper->addMapping(ui->dbEditMobile, 7);
    mapper->addMapping(ui->dbEditAge, 8);
    mapper->addMapping(ui->dbEditCreatedTimeStamp, 9);
    mapper->setCurrentIndex(rowNumber);

    connect(ui->btSave, &QPushButton::clicked, this, &PatientEditView::onSaveClicked);
    connect(ui->btCancel, &QPushButton::clicked, this, &PatientEditView::onCancelClicked);
}

void PatientEditView::setRowNumber(int row)
{
    rowNumber = row;
    if (mapper)
        mapper->setCurrentIndex(rowNumber);
}

void PatientEditView::onSaveClicked()
{
    if (ui->dbEditName->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "保存失败", "姓名为必填项，请填写后再保存");
        return;
    }

    mapper->submit();
    if (!IDatabase::getInstance()->submitPatientEdit())
        QMessageBox::warning(this, "保存失败", "数据写入数据库失败，请检查数据库连接");
    emit goPreviousView();
}

void PatientEditView::onCancelClicked()
{
    emit goPreviousView();
}
