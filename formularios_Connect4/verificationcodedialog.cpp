#include "utils.h"
#include "verificationcodedialog.h"
#include "rememberpasswordenddialog.h"
#include "ui_verificationcodedialog.h"
#include <QFile>
#include <QMessageBox>
#include <QRandomGenerator>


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

    // Establecer tamanyo fijo para los campos del codigo
    ui->firstnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);
    ui->secondnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);
    ui->thirdnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);
    ui->fourthnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE,LINEEDIT_NUMBER_SIZE);

    // Establecer contenido maximo de los campos del codigo
    ui->firstnumberLineEdit->setMaxLength(1);
    ui->secondnumberLineEdit->setMaxLength(1);
    ui->thirdnumberLineEdit->setMaxLength(1);
    ui->fourthnumberLineEdit->setMaxLength(1);

    // Configurar el orden del tab
    ui->firstnumberLineEdit->setFocus();  // Establecer el primer widget (firstnumberLineEdit) con foco
    QWidget::setTabOrder(ui->firstnumberLineEdit, ui->secondnumberLineEdit);
    QWidget::setTabOrder(ui->secondnumberLineEdit, ui->thirdnumberLineEdit);
    QWidget::setTabOrder(ui->thirdnumberLineEdit, ui->fourthnumberLineEdit);
    QWidget::setTabOrder(ui->fourthnumberLineEdit, ui->verifyCodeButton);
    QWidget::setTabOrder(ui->verifyCodeButton, ui->forwardButton);
    QWidget::setTabOrder(ui->forwardButton, ui->firstnumberLineEdit);
    QWidget::setTabOrder(ui->errorButton, ui->firstnumberLineEdit);

    // Deshabilitar campos
    ui->secondnumberLineEdit->setEnabled(false);
    ui->thirdnumberLineEdit->setEnabled(false);
    ui->fourthnumberLineEdit->setEnabled(false);
    ui->verifyCodeButton->setEnabled(false);

    // Ocultar mensaje de error
    ui->errorFrame->setVisible(false);

    // Configurar las label de error para que el texto se ajuste al tamanyo de la label
    ui->errorLabel->setWordWrap(true);

    // Establecer boton de verificar como predeterminado
    ui->verifyCodeButton->setDefault(true);

    // Conectar la señal textChanged del QLineEdit al slot
    connect(ui->firstnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);
    connect(ui->secondnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);
    connect(ui->thirdnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);
    connect(ui->fourthnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);


    // Conectar el botón de registrarse
    connect(ui->verifyCodeButton, &QPushButton::clicked, this, &VerificationCodeDialog::onVerifyCodeClicked);

    // Conectar el botón de reenviar
    connect(ui->forwardButton, &QPushButton::clicked, this, &VerificationCodeDialog::onForwardClicked);

    // Conectar el botón de reenviar
    connect(ui->errorButton, &QPushButton::clicked, this, &VerificationCodeDialog::onErrorButtonClicked);

    // Generar y mostrar codigo de verificacion
    generateRandomCode();
}

VerificationCodeDialog::~VerificationCodeDialog()
{
    delete ui;
}

void VerificationCodeDialog::onVerifyCodeClicked()
{
    int firstNumberIntroduced = ui->firstnumberLineEdit->text().toInt();
    int secondNumberIntroduced = ui->secondnumberLineEdit->text().toInt();
    int thirdNumberIntroduced = ui->thirdnumberLineEdit->text().toInt();
    int fourthNumberIntroduced = ui->fourthnumberLineEdit->text().toInt();

    if (firstNumberIntroduced == firstCodeNumber && secondNumberIntroduced == secondCodeNumber &&
        thirdNumberIntroduced == thirdCodeNumber && fourthNumberIntroduced == fourthCodeNumber)
    {
        // Ocultar mensaje de error si estuviese visible
        ui->errorFrame->setVisible(false);

        // Cerrar el dialogo actual
        this->close();

        // Crear y mostrar RememberPasswordEndDialog
        RememberPasswordEndDialog rememberPasswordEndDialog;
        rememberPasswordEndDialog.exec();
    }
    else
    {
        ui->errorFrame->setVisible(true);
        ui->errorButton->setFocus();
    }
}

void VerificationCodeDialog::onErrorButtonClicked()
{
    ui->errorFrame->setVisible(false);
}

void VerificationCodeDialog::onNumberChanged()
{
    bool firstFilled = false;
    QLineEdit * modifiedLineEdit = qobject_cast<QLineEdit *>(sender());
    if(modifiedLineEdit == ui->firstnumberLineEdit)
    {
        if(!ui->firstnumberLineEdit->text().isEmpty() && ui->secondnumberLineEdit->text().isEmpty())
        {
            ui->secondnumberLineEdit->setEnabled(true);
            ui->secondnumberLineEdit->setFocus();
        }
    }
    else if(modifiedLineEdit == ui->secondnumberLineEdit)
    {
        if(!ui->secondnumberLineEdit->text().isEmpty() && ui->thirdnumberLineEdit->text().isEmpty())
        {
            ui->thirdnumberLineEdit->setEnabled(true);
            ui->thirdnumberLineEdit->setFocus();
        }
    }
    else if(modifiedLineEdit == ui->thirdnumberLineEdit)
    {
        if(!ui->thirdnumberLineEdit->text().isEmpty() && ui->fourthnumberLineEdit->text().isEmpty())
        {
            ui->fourthnumberLineEdit->setEnabled(true);
            ui->fourthnumberLineEdit->setFocus();
        }
    }

    if(!ui->firstnumberLineEdit->text().isEmpty() && !ui->secondnumberLineEdit->text().isEmpty()
        && !ui->thirdnumberLineEdit->text().isEmpty() && !ui->fourthnumberLineEdit->text().isEmpty())
    {
        // Si todos los campos estan rellenos, habilitar boton de verificar
        ui->verifyCodeButton->setEnabled(true);
        ui->verifyCodeButton->setFocus();
    }
    else
    {
        // Si no, deshabilitarlo
        ui->verifyCodeButton->setEnabled(false);
    }
}

void VerificationCodeDialog::onForwardClicked()
{
    // Generar y mostrar codigo de verificacion
    generateRandomCode();
}

void VerificationCodeDialog::generateRandomCode()
{
    // Generar el codigo de verificacion aleatoriamente
    firstCodeNumber = QRandomGenerator::global()->bounded(9);
    secondCodeNumber = QRandomGenerator::global()->bounded(9);
    thirdCodeNumber = QRandomGenerator::global()->bounded(9);
    fourthCodeNumber = QRandomGenerator::global()->bounded(9);

    // Mostrar el codigo de verificacion para simular envio por correo
    QString verificationCode = QString::number(firstCodeNumber) + QString::number(secondCodeNumber) +
                               QString::number(thirdCodeNumber) + QString::number(fourthCodeNumber);
    Utils::showEmailMessageBox(verificationCode);
}
