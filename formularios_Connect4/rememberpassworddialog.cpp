/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo implementa la lógica de la clase RememberPasswordDialog, que representa una ventana
 * de nuestra aplicación para recuperar la contraseña de un usuario en el juego de Conecta 4. Proporciona
 * funcionalidad para ingresar el nombre de usuario y correo electrónico, validar los datos, y enviar un código
 * de verificación si la información es válida.
 */

#include "verificationcodedialog.h"
#include "rememberpassworddialog.h"
#include "ui_rememberpassworddialog.h"
#include <QFile>

/**
 * @brief Constructor de la clase RememberPasswordDialog.
 *
 * Inicializa la interfaz de usuario, establece un tamaño máximo para la ventana, carga hojas de estilo,
 * configura el orden de tabulación entre widgets y conecta señales con sus correspondientes slots.
 *
 * @param parent Puntero al widget padre, por defecto es nullptr.
 */
RememberPasswordDialog::RememberPasswordDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RememberPasswordDialog)
{
    ui->setupUi(this);

    // Establecer el tamaño máximo de la ventana
    this->setMaximumSize(400, 500);

    // Cargar la hoja de estilos desde los recursos
    QFile file(":/estilos/rememberPasswordEstilos.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet);
        file.close();
    }

    // Configurar el tamaño fijo y restricciones de los campos de texto
    ui->usernameLineEdit->setFixedSize(250, 30);
    ui->usernameLineEdit->setMaxLength(15);
    ui->emailLineEdit->setFixedSize(250, 30);

    // Configurar el orden de tabulación
    ui->usernameLineEdit->setFocus();  // El foco inicial está en el campo de nombre de usuario
    QWidget::setTabOrder(ui->usernameLineEdit, ui->emailLineEdit);
    QWidget::setTabOrder(ui->emailLineEdit, ui->sendCodeButton);
    QWidget::setTabOrder(ui->sendCodeButton, ui->usernameLineEdit);
    QWidget::setTabOrder(ui->errorButton, ui->usernameLineEdit);

    // Ocultar el cuadro de error inicialmente
    ui->errorFrame->setVisible(false);

    // Permitir que el texto del cuadro de error se ajuste automáticamente
    ui->errorLabel->setWordWrap(true);

    // Establecer el botón de enviar código como predeterminado
    ui->sendCodeButton->setDefault(true);

    // Conectar señales con sus respectivos slots
    connect(ui->sendCodeButton, &QPushButton::clicked, this, &RememberPasswordDialog::onSendCodeClicked);
    connect(ui->errorButton, &QPushButton::clicked, this, &RememberPasswordDialog::onErrorButtonClicked);
}

/**
 * @brief Destructor de la clase RememberPasswordDialog.
 *
 * Libera los recursos asignados a la interfaz de usuario.
 */
RememberPasswordDialog::~RememberPasswordDialog()
{
    delete ui;
}

/**
 * @brief Slot que se ejecuta cuando se hace clic en el botón de enviar código.
 *
 * Valida el nombre de usuario y el correo electrónico. Si son válidos, oculta el cuadro de error,
 * cierra el diálogo actual y abre el diálogo de verificación de código. Si no son válidos, muestra
 * el cuadro de error y establece el foco en el botón de cierre del error.
 */
void RememberPasswordDialog::onSendCodeClicked()
{
    if (validUsername() && validEmail())
    {
        // Ocultar mensaje de error si está visible
        ui->errorFrame->setVisible(false);

        // Cerrar el diálogo actual
        this->close();

        // Crear y mostrar VerificationCodeDialog
        VerificationCodeDialog verificationCodeDialog;
        verificationCodeDialog.exec();
    }
    else
    {
        // Mostrar mensaje de error
        ui->errorFrame->setVisible(true);
        ui->errorButton->setFocus();
    }
}

/**
 * @brief Slot que se ejecuta al hacer clic en el botón para cerrar el mensaje de error.
 *
 * Oculta el cuadro de error.
 */
void RememberPasswordDialog::onErrorButtonClicked()
{
    ui->errorFrame->setVisible(false);
}

/**
 * @brief Valida si el nombre de usuario ingresado es válido.
 *
 * Comprueba que el campo no esté vacío y verifica si el usuario existe (la lógica para
 * buscar el usuario está simulada en este ejemplo).
 *
 * @return true si el nombre de usuario es válido, false en caso contrario.
 */
bool RememberPasswordDialog::validUsername()
{
    QString text = ui->usernameLineEdit->text();

    if (text.isEmpty())
    {
        return false;
    }

    // Lógica de validación del usuario
    //if (searchUsername(text))
    if (true)
    {
        // Si el usuario existe
        return true;
    }
    else
    {
        // Si el usuario no existe
        return false;
    }
}

/**
 * @brief Valida si el correo electrónico ingresado es válido.
 *
 * Comprueba que el campo no esté vacío y verifica si el correo coincide con el usuario (la lógica
 * para buscar el correo está simulada en este ejemplo).
 *
 * @return true si el correo electrónico es válido, false en caso contrario.
 */
bool RememberPasswordDialog::validEmail()
{
    QString text = ui->emailLineEdit->text();

    if (text.isEmpty())
    {
        return false;
    }

    // Lógica de validación del correo
    //if (searchEmail(text))
    if (true)
    {
        // Si el correo coincide con el usuario indicado
        return true;
    }
    else
    {
        // Si no coincide
        return false;
    }
}
