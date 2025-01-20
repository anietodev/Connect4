#include "verificationcodedialog.h"
#include "ui_verificationcodedialog.h"
#include <QFile>

#define LINEEDIT_NUMBER_SIZE 60

VerificationCodeDialog::VerificationCodeDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::VerificationCodeDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(600,500);

    // Cargar la hoja de estilos
    QFile file(":/estilos/verificationCodeEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    ui->firstnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);
    ui->secondnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);
    ui->thirdnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);
    ui->fourthnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);
}

VerificationCodeDialog::~VerificationCodeDialog()
{
    delete ui;
}
