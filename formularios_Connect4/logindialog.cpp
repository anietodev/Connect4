/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo implementa la lógica de la clase LoginDialog, que representa una ventana de inicio
 * de sesión en una aplicación. Incluye funcionalidad para introducir el nombre de usuario y contraseña,
 * mostrar u ocultar la contraseña, manejar errores, y redirigir a las ventanas de registro o recuperación
 * de contraseña.
 */

#include "rememberpassworddialog.h"
#include "signupdialog.h"
#include "logindialog.h"
#include "utils.h"
#include <QMessageBox>
#include "ui_logindialog.h"
#include <QFile>

/**
 * @brief Constructor de la clase LoginDialog.
 *
 * Configura la interfaz de usuario, carga estilos desde un archivo externo, inicializa los widgets de entrada
 * y conecta señales con sus correspondientes slots.
 *
 * @param parent Puntero al widget padre, por defecto es nullptr.
 */
LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(400, 500);

    // Cargar la hoja de estilos desde recursos
    QFile file(":/estilos/loginEstilos.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet);
        file.close();
    }

    // Configurar los campos de entrada
    ui->usernameLineEdit->setFixedSize(200, 30);
    ui->usernameLineEdit->setMaxLength(15);
    ui->passwordLineEdit->setFixedSize(200, 30);
    ui->passwordLineEdit->setMaxLength(20);

    // Configurar el orden de tabulación
    ui->usernameLineEdit->setFocus();
    QWidget::setTabOrder(ui->usernameLineEdit, ui->passwordLineEdit);
    QWidget::setTabOrder(ui->passwordLineEdit, ui->forgotPasswordButton);
    QWidget::setTabOrder(ui->forgotPasswordButton, ui->loginButton);
    QWidget::setTabOrder(ui->loginButton, ui->signupButton);
    QWidget::setTabOrder(ui->signupButton, ui->usernameLineEdit);
    QWidget::setTabOrder(ui->errorButton, ui->usernameLineEdit);

    // Ocultar el mensaje de error por defecto
    ui->errorFrame->setVisible(false);

    // Permitir que el texto del mensaje de error se ajuste automáticamente
    ui->errorLabel->setWordWrap(true);

    // Configurar el campo de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);

    // Establecer el botón de inicio de sesión como predeterminado
    ui->loginButton->setDefault(true);

    // Configurar la acción para mostrar/ocultar la contraseña
    togglePasswordAction = new QAction(ui->passwordLineEdit);
    ui->passwordLineEdit->addAction(togglePasswordAction, QLineEdit::TrailingPosition);
    togglePasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    togglePasswordAction->setToolTip("Mostrar/ocultar la contraseña");

    // Conectar señales y slots
    connect(ui->loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(ui->signupButton, &QPushButton::clicked, this, &LoginDialog::onSignupClicked);
    connect(ui->forgotPasswordButton, &QPushButton::clicked, this, &LoginDialog::onForgotPasswordClicked);
    connect(ui->errorButton, &QPushButton::clicked, this, &LoginDialog::onErrorButtonClicked);
    connect(togglePasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->passwordLineEdit);
    });
}

/**
 * @brief Destructor de la clase LoginDialog.
 *
 * Libera los recursos asignados a la interfaz de usuario.
 */
LoginDialog::~LoginDialog()
{
    delete ui;
}

/**
 * @brief Maneja el evento del botón de inicio de sesión.
 *
 * Valida los campos de usuario y contraseña. Si son válidos, cierra el diálogo. De lo contrario, muestra un mensaje de error.
 */
void LoginDialog::onLoginClicked()
{
    if (validUsername() && validPassword())
    {
        ui->errorFrame->setVisible(false); // Ocultar mensaje de error si está visible
        accept(); // Cierra el diálogo con resultado "Aceptado"
    }
    else
    {
        ui->errorFrame->setVisible(true); // Mostrar mensaje de error
        ui->errorButton->setFocus();
    }
}

/**
 * @brief Maneja el evento del botón de registro.
 *
 * Cierra la ventana actual y abre la ventana de registro.
 */
void LoginDialog::onSignupClicked()
{
    ui->errorFrame->setVisible(false); // Ocultar mensaje de error si está visible
    this->close(); // Cerrar el diálogo actual

    SignupDialog signupDialog; // Crear y mostrar la ventana de registro
    signupDialog.exec();
}

/**
 * @brief Maneja el evento del botón de recuperación de contraseña.
 *
 * Cierra la ventana actual y abre la ventana para recuperar la contraseña.
 */
void LoginDialog::onForgotPasswordClicked()
{
    ui->errorFrame->setVisible(false); // Ocultar mensaje de error si está visible
    this->close(); // Cerrar el diálogo actual

    RememberPasswordDialog rememberPasswordDialog; // Crear y mostrar la ventana de recuperación de contraseña
    rememberPasswordDialog.exec();
}

/**
 * @brief Maneja el evento del botón de cierre del mensaje de error.
 *
 * Oculta el marco de error.
 */
void LoginDialog::onErrorButtonClicked()
{
    ui->errorFrame->setVisible(false);
}

/**
 * @brief Alterna la visibilidad de la contraseña en un campo de entrada.
 *
 * Cambia entre mostrar y ocultar el texto del campo de entrada.
 *
 * @param lineEdit Puntero al QLineEdit cuyo contenido se desea alternar.
 */
void LoginDialog::togglePasswordVisibility(QLineEdit * lineEdit)
{
    if (!lineEdit) return;

    if (lineEdit->echoMode() == QLineEdit::Password)
    {
        lineEdit->setEchoMode(QLineEdit::Normal); // Mostrar texto
        Utils::addIconToLineEdit(lineEdit, ":/images/icons/eye_open.png");
    }
    else
    {
        lineEdit->setEchoMode(QLineEdit::Password); // Ocultar texto
        Utils::addIconToLineEdit(lineEdit, ":/images/icons/eye_closed.png");
    }
}

/**
 * @brief Valida el nombre de usuario ingresado.
 *
 * Implementación actual que siempre devuelve true. Se puede personalizar para verificar reglas específicas.
 *
 * @return true Si el nombre de usuario es válido.
 */
bool LoginDialog::validUsername()
{
    QString username = ui->usernameLineEdit->text();
    return true; // Implementación básica (personalizable)
}

/**
 * @brief Valida la contraseña ingresada.
 *
 * Implementación actual que siempre devuelve true. Se puede personalizar para verificar reglas específicas.
 *
 * @return true Si la contraseña es válida.
 */
bool LoginDialog::validPassword()
{
    QString password = ui->passwordLineEdit->text();
    return true; // Implementación básica (personalizable)
}
