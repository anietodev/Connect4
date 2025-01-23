/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo implementa la lógica de la clase SignupDialog, que representa una ventana
 * de registro en la aplicación. La ventana permite al usuario proporcionar un nombre de usuario, correo electrónico,
 * contraseña, y otros datos necesarios para registrarse. Incluye validaciones en tiempo real, funcionalidad para
 * subir imágenes de perfil y conectividad con otras ventanas de la aplicación.
 */

#include "utils.h"
#include "logindialog.h"
#include "signupdialog.h"
#include "signupsuccessfuldialog.h"
#include "ui_signupdialog.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QFile>

/**
 * @brief Constructor de la clase SignupDialog.
 * Inicializa los elementos gráficos, aplica configuraciones de estilo, y conecta señales con los slots.
 * @param parent Puntero al widget padre (opcional, por defecto nullptr).
 */
SignupDialog::SignupDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SignupDialog)
    , validUsername(false)
    , validEmail(false)
    , validPassword(false)
    , validConfirmPassword(false)
{
    ui->setupUi(this);

    // Configurar el tamaño máximo de la ventana
    this->setMaximumSize(500, 700);

    // Cargar la hoja de estilos desde un recurso externo
    QFile file(":/estilos/signupEstilos.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar la hoja de estilos
        file.close();
    }

    // Configurar propiedades de los campos de texto
    ui->usernameLineEdit->setFixedSize(250, 30);
    ui->usernameLineEdit->setMaxLength(15);
    ui->usernameLineEdit->setPlaceholderText("ej.,Pepe_Palotes24");
    ui->emailLineEdit->setFixedSize(250, 30);
    ui->emailLineEdit->setPlaceholderText("ej.,pepepalotes24@gmail.com");
    ui->passwordLineEdit->setFixedSize(250, 30);
    ui->passwordLineEdit->setMaxLength(20);
    ui->confirmPasswordLineEdit->setFixedSize(250, 30);
    ui->confirmPasswordLineEdit->setMaxLength(20);

    // Configurar el orden del tab para la navegación entre campos
    ui->usernameLineEdit->setFocus(); // Establecer foco inicial en el campo de nombre de usuario
    QWidget::setTabOrder(ui->usernameLineEdit, ui->emailLineEdit);
    QWidget::setTabOrder(ui->emailLineEdit, ui->passwordLineEdit);
    QWidget::setTabOrder(ui->passwordLineEdit, ui->confirmPasswordLineEdit);
    QWidget::setTabOrder(ui->confirmPasswordLineEdit, ui->birthdateDateEdit);
    QWidget::setTabOrder(ui->birthdateDateEdit, ui->uploadFileButton);
    QWidget::setTabOrder(ui->uploadFileButton, ui->signupButton);
    QWidget::setTabOrder(ui->signupButton, ui->loginButton);

    // Ocultar inicialmente las etiquetas de error
    Utils::hideLabel(ui->errorUsernameLabel);
    Utils::hideLabel(ui->errorEmailLabel);
    Utils::hideLabel(ui->errorPasswordLabel);
    Utils::hideLabel(ui->errorConfirmPasswordLabel);

    // Hacer que el texto de las etiquetas de error se ajuste automáticamente
    ui->errorUsernameLabel->setWordWrap(true);
    ui->errorEmailLabel->setWordWrap(true);
    ui->errorPasswordLabel->setWordWrap(true);
    ui->errorConfirmPasswordLabel->setWordWrap(true);

    // Configurar los campos de contraseña para ocultar los caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);
    ui->confirmPasswordLineEdit->setEchoMode(QLineEdit::Password);

    // Configurar botones para mostrar/ocultar contraseñas
    togglePasswordAction = new QAction(ui->passwordLineEdit);
    ui->passwordLineEdit->addAction(togglePasswordAction, QLineEdit::TrailingPosition);
    togglePasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    togglePasswordAction->setToolTip("Mostrar/ocultar la contraseña");

    toggleConfirmPasswordAction = new QAction(ui->confirmPasswordLineEdit);
    ui->confirmPasswordLineEdit->addAction(toggleConfirmPasswordAction, QLineEdit::TrailingPosition);
    toggleConfirmPasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    toggleConfirmPasswordAction->setToolTip("Mostrar/ocultar la contraseña");

    // Configurar el botón de subida de archivos
    QIcon icon(":/images/icons/upload-sign.svg");
    ui->uploadFileButton->setIcon(icon);

    // Configurar imagen de avatar por defecto
    QString imagePath = ":/images/avatars/default.png";
    Utils::setCircularImage(ui->avatarImageLabel, imagePath, 40);

    // Conectar señales a los slots correspondientes
    connect(ui->usernameLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateUsername);
    connect(ui->emailLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateEmail);
    connect(ui->passwordLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validatePassword);
    connect(ui->confirmPasswordLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateConfirmPassword);
    connect(ui->signupButton, &QPushButton::clicked, this, &SignupDialog::onSignupClicked);
    connect(ui->uploadFileButton, &QPushButton::clicked, this, &SignupDialog::on_uploadFile_clicked);
    connect(togglePasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->passwordLineEdit);
    });
    connect(toggleConfirmPasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->confirmPasswordLineEdit);
    });
    connect(ui->loginButton, &QPushButton::clicked, this, &SignupDialog::onLoginClicked);
}

/**
 * @brief Destructor de la clase SignupDialog.
 * Libera la memoria asociada a la interfaz de usuario.
 */
SignupDialog::~SignupDialog()
{
    delete ui;
}

/**
 * @brief Maneja la acción al hacer clic en el botón de registro.
 *
 * Verifica que todos los campos sean válidos. Si lo son, cierra el cuadro de diálogo
 * actual y muestra un cuadro de diálogo de registro exitoso. Si no son válidos,
 * muestra mensajes de error en los campos correspondientes y coloca el foco en el
 * primer campo inválido.
 */
void SignupDialog::onSignupClicked()
{
    if (validUsername && validEmail && validPassword && validConfirmPassword)
    {
        // Cerrar el diálogo actual
        this->close();

        // Crear y mostrar SignupSuccessfulDialog
        SignupSuccessfulDialog signupSuccessfulDialog;
        signupSuccessfulDialog.exec();
    }
    else
    {
        // Validar cada campo y mostrar errores si están vacíos
        if (ui->usernameLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere nombre de usuario";
            Utils::showLabelWithText(ui->errorUsernameLabel, errorText);
            ui->usernameLineEdit->setStyleSheet("color: red; border: 2px solid red;");
            validUsername = false;
        }
        if (ui->emailLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere correo electrónico";
            Utils::showLabelWithText(ui->errorEmailLabel, errorText);
            ui->emailLineEdit->setStyleSheet("color: red; border: 2px solid red;");
            validEmail = false;
        }
        if (ui->passwordLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere contraseña";
            Utils::showLabelWithText(ui->errorPasswordLabel, errorText);
            ui->passwordLineEdit->setStyleSheet("color: red; border: 2px solid red;");
            validPassword = false;
        }
        if (ui->confirmPasswordLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere confirmar contraseña";
            Utils::showLabelWithText(ui->errorConfirmPasswordLabel, errorText);
            ui->confirmPasswordLineEdit->setStyleSheet("color: red; border: 2px solid red;");
            validConfirmPassword = false;
        }

        // Poner el foco en el primer campo inválido
        if (!validUsername)
        {
            ui->usernameLineEdit->setFocus();
        }
        else if (!validEmail)
        {
            ui->emailLineEdit->setFocus();
        }
        else if (!validPassword)
        {
            ui->passwordLineEdit->setFocus();
        }
        else if (!validConfirmPassword)
        {
            ui->confirmPasswordLineEdit->setFocus();
        }
    }
}

/**
 * @brief Maneja la acción al hacer clic en el botón de iniciar sesión.
 *
 * Cierra el cuadro de diálogo de registro actual y abre el cuadro de diálogo
 * para iniciar sesión.
 */
void SignupDialog::onLoginClicked()
{
    // Cerrar el diálogo actual
    this->close();

    // Crear y mostrar LoginDialog
    LoginDialog loginDialog;
    loginDialog.exec();
}

/**
 * @brief Maneja la acción al hacer clic en el botón para subir archivo.
 *
 * Abre un cuadro de diálogo para que el usuario seleccione una imagen de su dispositivo.
 * Si se selecciona un archivo, actualiza el avatar mostrado en el cuadro de diálogo
 * con la imagen elegida.
 */
void SignupDialog::on_uploadFile_clicked()
{
    // Abrir un cuadro de diálogo para seleccionar una imagen
    QString filePath = QFileDialog::getOpenFileName(this, "Seleccionar Imagen", "", "Imágenes (*.png *.jpg *.jpeg *.bmp)");

    // Si el usuario selecciona un archivo, actualizar el avatar
    if (!filePath.isEmpty())
    {
        Utils::setCircularImage(ui->avatarImageLabel, filePath, 40);
    }
}

/**
 * @brief Valida el nombre de usuario en tiempo real.
 * Asegura que el nombre de usuario cumpla con los requisitos de longitud y caracteres permitidos.
 */
void SignupDialog::validateUsername()
{
    QString text = ui->usernameLineEdit->text();
    QRegularExpression usernameRegex("^[a-zA-Z0-9_-]{6,15}$"); // Requisitos: 6-15 caracteres, letras, números, guiones
    QRegularExpressionValidator validator(usernameRegex);

    int pos = 0;
    QValidator::State state = validator.validate(text, pos);

    if (state == QValidator::Acceptable) {
        ui->usernameLineEdit->setStyleSheet("color: green; border: 2px solid green;");
        Utils::hideLabel(ui->errorUsernameLabel);
        validUsername = true;
    }
    else
    {
        QString errorText = "El nombre de usuario debe tener entre 6 y 15 caracteres, solo letras, números, '_' o '-'";
        Utils::showLabelWithText(ui->errorUsernameLabel, errorText);
        ui->usernameLineEdit->setStyleSheet("color: red; border: 2px solid red;");
        validUsername = false;
    }
}

/**
 * @brief Valida el email en tiempo real.
 * Asegura que el email cumpla con los requisitos de longitud y caracteres permitidos.
 */
void SignupDialog::validateEmail()
{
    QString email = ui->emailLineEdit->text();

    // Expresion regular para un correo electronico valido
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");

    // Crear el validador
    QRegularExpressionValidator validator(emailRegex);

    int pos = 0;  // Posición inicial para la validación
    QValidator::State state = validator.validate(email, pos);

    if (state == QValidator::Acceptable)
    {
        // Si el correo es válido
        ui->emailLineEdit->setStyleSheet("color: green; border: 2px solid green;");
        Utils::hideLabel(ui->errorEmailLabel);

        validEmail = true;
    }
    else
    {
        // Si el correo no es válido
        QString errorText = "Por favor introduce una dirección de correo válida";
        Utils::showLabelWithText(ui->errorEmailLabel, errorText);
        ui->emailLineEdit->setStyleSheet("color: red; border: 2px solid red;");

        validEmail = false;

        if(email.isEmpty())
        {
            ui->emailLineEdit->setPlaceholderText("");
        }
    }
}

/**
 * @brief Valida la contraseña en tiempo real.
 * Asegura que la contraseña cumpla con los requisitos de longitud y caracteres permitidos.
 */
void SignupDialog::validatePassword()
{
    QString text = ui->passwordLineEdit->text();

    // Definir una expresión regular para un nombre de usuario válido
    QRegularExpression passwordRegex("^(?=.*[a-z])(?=.*[A-Z])(?=.*\\d)(?=.*[!@#$%&*()\\-+=]).{8,20}$");

    QRegularExpressionValidator validator(passwordRegex);

    int pos = 0;  // Posición inicial para la validación
    QValidator::State state = validator.validate(text, pos);

    if (state == QValidator::Acceptable)
    {
        // Si es válido, muestra un mensaje positivo
        ui->passwordLineEdit->setStyleSheet("color: green; border: 2px solid green;");
        Utils::hideLabel(ui->errorPasswordLabel);

        validPassword = true;
    }
    else
    {
        // Si es invalido, muestra un mensaje de error

        // La contraseña contiene entre 8 y 20 caracteres, incorpora al menos una letra en mayúsculas y minúsculas, así como algún dígito y algún carácter especial (!@#$%&*()-+=)
        QString errorText = "La contraseña debe tener entre 8 y 20 caracteres, incluyendo mayúsculas, minúsculas, dígitos y caracteres especiales";
        Utils::showLabelWithText(ui->errorPasswordLabel, errorText);
        ui->passwordLineEdit->setStyleSheet("color: red; border: 2px solid red;");

        validPassword = false;
    }
}

/**
 * @brief Valida la repetición de contraseña en tiempo real.
 * Asegura que la repetición de contraseña coincida con la contraseña previamente introducida.
 */
void SignupDialog::validateConfirmPassword()
{
    QString password = ui->passwordLineEdit->text();
    QString confirmPassword = ui->confirmPasswordLineEdit->text();

    if (password == confirmPassword)
    {
        // Si las contraseñas coinciden
        ui->confirmPasswordLineEdit->setStyleSheet("color: green; border: 2px solid green;");
        Utils::hideLabel(ui->errorConfirmPasswordLabel);

        validConfirmPassword = true;
    }
    else
    {
        // Si las contraseñas no coinciden
        QString errorText = "Las contraseñas no coinciden";
        Utils::showLabelWithText(ui->errorConfirmPasswordLabel, errorText);
        ui->confirmPasswordLineEdit->setStyleSheet("color: red; border: 2px solid red;");

        validConfirmPassword = false;
    }
}


/**
 * @brief Muestra u oculta la contraseña en un QLineEdit.
 *
 * Esta función alterna entre el modo de visibilidad de contraseña en un campo QLineEdit.
 * Si la contraseña está oculta, se muestra el texto y se cambia el icono correspondiente.
 * Si está visible, se oculta el texto nuevamente.
 *
 * @param lineEdit Puntero al QLineEdit que contiene la contraseña.
 */
void SignupDialog::togglePasswordVisibility(QLineEdit *lineEdit)
{
    if (!lineEdit) return;  // Verificar que el QLineEdit no sea nulo

    if (lineEdit->echoMode() == QLineEdit::Password)
    {
        lineEdit->setEchoMode(QLineEdit::Normal);  // Mostrar el texto
        Utils::addIconToLineEdit(lineEdit, ":/images/icons/eye_open.png");
    }
    else
    {
        lineEdit->setEchoMode(QLineEdit::Password);  // Ocultar el texto
        Utils::addIconToLineEdit(lineEdit, ":/images/icons/eye_closed.png");
    }
}
