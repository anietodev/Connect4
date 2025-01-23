/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo implementa la clase VerificationCodeDialog, que gestiona una ventana para ingresar
 * un código de verificación. Incluye funcionalidades como generación de códigos aleatorios, validación del código,
 * control de foco entre campos de entrada y manejo de errores.
 */

#include "utils.h"
#include "verificationcodedialog.h"
#include "rememberpasswordenddialog.h"
#include "ui_verificationcodedialog.h"
#include <QFile>
#include <QMessageBox>
#include <QRandomGenerator>

#define LINEEDIT_NUMBER_SIZE 60 // Tamaño fijo para los campos de entrada del código

/**
 * @brief Constructor de la clase VerificationCodeDialog.
 *
 * Inicializa la interfaz de usuario, configura los elementos de la ventana,
 * carga las hojas de estilo, genera un código aleatorio de verificación y
 * conecta señales con sus respectivos slots.
 *
 * @param parent Puntero al widget padre, por defecto es nullptr.
 */
VerificationCodeDialog::VerificationCodeDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::VerificationCodeDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(600, 500);

    // Cargar y aplicar la hoja de estilos
    QFile file(":/estilos/verificationCodeEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet);
        file.close();
    }

    // Configurar tamaño y propiedades de los campos de entrada
    ui->firstnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE, LINEEDIT_NUMBER_SIZE);
    ui->secondnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE, LINEEDIT_NUMBER_SIZE);
    ui->thirdnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE, LINEEDIT_NUMBER_SIZE);
    ui->fourthnumberLineEdit->setFixedSize(LINEEDIT_NUMBER_SIZE, LINEEDIT_NUMBER_SIZE);

    ui->firstnumberLineEdit->setMaxLength(1);
    ui->secondnumberLineEdit->setMaxLength(1);
    ui->thirdnumberLineEdit->setMaxLength(1);
    ui->fourthnumberLineEdit->setMaxLength(1);

    // Configurar orden de tabulación
    ui->firstnumberLineEdit->setFocus();
    QWidget::setTabOrder(ui->firstnumberLineEdit, ui->secondnumberLineEdit);
    QWidget::setTabOrder(ui->secondnumberLineEdit, ui->thirdnumberLineEdit);
    QWidget::setTabOrder(ui->thirdnumberLineEdit, ui->fourthnumberLineEdit);
    QWidget::setTabOrder(ui->fourthnumberLineEdit, ui->verifyCodeButton);
    QWidget::setTabOrder(ui->verifyCodeButton, ui->forwardButton);

    // Configurar estado inicial de los elementos
    ui->secondnumberLineEdit->setEnabled(false);
    ui->thirdnumberLineEdit->setEnabled(false);
    ui->fourthnumberLineEdit->setEnabled(false);
    ui->verifyCodeButton->setEnabled(false);
    ui->errorFrame->setVisible(false); // Ocultar mensaje de error
    ui->errorLabel->setWordWrap(true); // Ajustar texto de error al tamaño de la etiqueta
    ui->verifyCodeButton->setDefault(true); // Establecer como predeterminado

    // Conectar señales a slots
    connect(ui->firstnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);
    connect(ui->secondnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);
    connect(ui->thirdnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);
    connect(ui->fourthnumberLineEdit, &QLineEdit::textChanged, this, &VerificationCodeDialog::onNumberChanged);

    connect(ui->verifyCodeButton, &QPushButton::clicked, this, &VerificationCodeDialog::onVerifyCodeClicked);
    connect(ui->forwardButton, &QPushButton::clicked, this, &VerificationCodeDialog::onForwardClicked);
    connect(ui->errorButton, &QPushButton::clicked, this, &VerificationCodeDialog::onErrorButtonClicked);

    // Generar y mostrar el código de verificación inicial
    generateRandomCode();
}

/**
 * @brief Destructor de la clase VerificationCodeDialog.
 *
 * Libera los recursos asociados a la interfaz de usuario.
 */
VerificationCodeDialog::~VerificationCodeDialog()
{
    delete ui;
}

/**
 * @brief Slot que valida el código ingresado por el usuario.
 *
 * Verifica si el código introducido coincide con el generado. Si el código es válido,
 * cierra el diálogo actual y abre la ventana de éxito. Si no es válido, muestra un mensaje de error.
 */
void VerificationCodeDialog::onVerifyCodeClicked()
{
    int firstNumberIntroduced = ui->firstnumberLineEdit->text().toInt();
    int secondNumberIntroduced = ui->secondnumberLineEdit->text().toInt();
    int thirdNumberIntroduced = ui->thirdnumberLineEdit->text().toInt();
    int fourthNumberIntroduced = ui->fourthnumberLineEdit->text().toInt();

    // Verificar si el código es correcto
    if (firstNumberIntroduced == firstCodeNumber &&
        secondNumberIntroduced == secondCodeNumber &&
        thirdNumberIntroduced == thirdCodeNumber &&
        fourthNumberIntroduced == fourthCodeNumber)
    {
        ui->errorFrame->setVisible(false); // Ocultar mensaje de error
        this->close(); // Cerrar el cuadro de diálogo actual

        // Abrir el cuadro de diálogo de éxito
        RememberPasswordEndDialog rememberPasswordEndDialog;
        rememberPasswordEndDialog.exec();
    }
    else
    {
        ui->errorFrame->setVisible(true); // Mostrar mensaje de error
        ui->errorButton->setFocus(); // Enfocar botón de error
    }
}

/**
 * @brief Slot que oculta el mensaje de error al presionar el botón de error.
 */
void VerificationCodeDialog::onErrorButtonClicked()
{
    ui->errorFrame->setVisible(false);
}

/**
 * @brief Slot que controla los cambios en los campos de entrada del código.
 *
 * Habilita el siguiente campo de entrada cuando el usuario ingresa un número y
 * habilita el botón de verificación cuando todos los campos están llenos.
 */
void VerificationCodeDialog::onNumberChanged()
{
    QLineEdit * modifiedLineEdit = qobject_cast<QLineEdit *>(sender());
    if (modifiedLineEdit == ui->firstnumberLineEdit && !ui->firstnumberLineEdit->text().isEmpty())
    {
        ui->secondnumberLineEdit->setEnabled(true);
        ui->secondnumberLineEdit->setFocus();
    }
    else if (modifiedLineEdit == ui->secondnumberLineEdit && !ui->secondnumberLineEdit->text().isEmpty())
    {
        ui->thirdnumberLineEdit->setEnabled(true);
        ui->thirdnumberLineEdit->setFocus();
    }
    else if (modifiedLineEdit == ui->thirdnumberLineEdit && !ui->thirdnumberLineEdit->text().isEmpty())
    {
        ui->fourthnumberLineEdit->setEnabled(true);
        ui->fourthnumberLineEdit->setFocus();
    }

    // Habilitar o deshabilitar el botón de verificar según si todos los campos están llenos
    bool allFieldsFilled = !ui->firstnumberLineEdit->text().isEmpty() &&
                           !ui->secondnumberLineEdit->text().isEmpty() &&
                           !ui->thirdnumberLineEdit->text().isEmpty() &&
                           !ui->fourthnumberLineEdit->text().isEmpty();

    ui->verifyCodeButton->setEnabled(allFieldsFilled);

    if (allFieldsFilled)
    {
        ui->verifyCodeButton->setFocus();
    }
}

/**
 * @brief Genera un nuevo código de verificación aleatorio.
 *
 * Asigna valores aleatorios a las variables del código y simula el envío del
 * código por correo electrónico utilizando una ventana de mensaje.
 */
void VerificationCodeDialog::generateRandomCode()
{
    firstCodeNumber = QRandomGenerator::global()->bounded(9);
    secondCodeNumber = QRandomGenerator::global()->bounded(9);
    thirdCodeNumber = QRandomGenerator::global()->bounded(9);
    fourthCodeNumber = QRandomGenerator::global()->bounded(9);

    // Mostrar el código de verificación para simular envío por correo
    QString verificationCode = QString::number(firstCodeNumber) +
                               QString::number(secondCodeNumber) +
                               QString::number(thirdCodeNumber) +
                               QString::number(fourthCodeNumber);
    Utils::showEmailMessageBox(verificationCode);
}

/**
 * @brief Maneja el evento de reenviar código.
 *
 * Genera un nuevo código de verificación aleatorio y lo muestra al usuario. Limpia los campos de números.
 */
void VerificationCodeDialog::onForwardClicked()
{
    generateRandomCode();

    ui->firstnumberLineEdit->setFocus();
    ui->firstnumberLineEdit->setText("");
    ui->secondnumberLineEdit->setText("");
    ui->secondnumberLineEdit->setEnabled(false);
    ui->thirdnumberLineEdit->setText("");
    ui->thirdnumberLineEdit->setEnabled(false);
    ui->fourthnumberLineEdit->setText("");
    ui->fourthnumberLineEdit->setEnabled(false);
}
