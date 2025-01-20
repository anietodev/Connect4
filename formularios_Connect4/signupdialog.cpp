#include "utils.h"
#include "signupdialog.h"
#include "ui_signupdialog.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QFile>

SignupDialog::SignupDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SignupDialog)
    , validUsername(false)
    , validEmail(false)
    , validPassword(false)
    , validConfirmPassword(false)
{
    ui->setupUi(this);
    this->setMaximumSize(500,700);

    // Establecer un tamaño fijo para los campos
    ui->usernameLineEdit->setFixedSize(250, 30);
    ui->usernameLineEdit->setMaxLength(15);
    ui->usernameLineEdit->setPlaceholderText("ej.,Pepe_Palotes24");
    ui->emailLineEdit->setFixedSize(250, 30);
    ui->emailLineEdit->setPlaceholderText("ej.,pepepalotes24@gmail.com");
    ui->passwordLineEdit->setFixedSize(250, 30);
    ui->passwordLineEdit->setMaxLength(20);
    ui->confirmPasswordLineEdit->setFixedSize(250, 30);
    ui->confirmPasswordLineEdit->setMaxLength(20);

    // Ocultar labels de error de los campos
    Utils::hideLabel(ui->errorUsernameLabel);
    Utils::hideLabel(ui->errorEmailLabel);
    Utils::hideLabel(ui->errorPasswordLabel);
    Utils::hideLabel(ui->errorConfirmPasswordLabel);

    // Establecer campos de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);
    ui->confirmPasswordLineEdit->setEchoMode(QLineEdit::Password);

    // Cargar la hoja de estilos
    QFile file(":/estilos/signupEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    // CONFIGURAR BOTONES DE INFORMACION
    ui->usernameToolButton->setIcon(QIcon(":/images/icons/infoIcon.png")); // Ruta al recurso
    //ui->usernameToolButton->setIconSize(QSize(16, 16));
    ui->usernameToolButton->setToolTip("El nombre de usuario debe contener entre 6 y 15 caracteres o dígitos sin espacios, pudiendo usar guiones o sub-guiones");
    ui->usernameToolButton->setToolButtonStyle(Qt::ToolButtonIconOnly);

    ui->passwordToolButton->setIcon(QIcon(":/images/icons/infoIcon.png")); // Ruta al recurso
    //ui->passwordToolButton->setIconSize(QSize(16, 16));
    ui->passwordToolButton->setToolTip("La contraseña contiene entre 8 y 20 caracteres, incorpora al menos una letra en mayúsculas y minúsculas, así como algún dígito y algún carácter especial (!@#$%&*()-+=)");
    ui->passwordToolButton->setToolButtonStyle(Qt::ToolButtonIconOnly);

    // CONFIGURAR BOTON UPLOAD
    QIcon icon(":/images/icons/upload-sign.svg");
    ui->uploadFileButton->setIcon(icon);
    //ui->uploadFileButton->setIconSize(QSize(10, 10));  // Cambiar el tamaño del ícono


    // CONFIGURAR IMAGEN AVATAR
    QString imagePath = ":/images/avatars/default.png";

    // Establecer imagen del avatar por defecto
    Utils::setCircularImage(ui->avatarImageLabel, imagePath, 40);


    // Conectar la señal textChanged del QLineEdit al slot de validacion
    connect(ui->usernameLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateUsername);
    connect(ui->emailLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateEmail);
    connect(ui->passwordLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validatePassword);
    connect(ui->confirmPasswordLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateConfirmPassword);

    // Conectar el botón de inicio de sesión
    connect(ui->signupButton, &QPushButton::clicked, this, &SignupDialog::onSignupClicked);

}

SignupDialog::~SignupDialog()
{
    delete ui;
}

void SignupDialog::onSignupClicked()
{
    if (validUsername && validEmail && validPassword && validConfirmPassword)
    {
        //authenticated = true;
        accept(); // Cierra el diálogo con resultado "Aceptado"
    }
    else
    {
        //QMessageBox::warning(this, "Registrarse", "Usuario, email o contraseña incorrectos.");
        //authenticated = false;
    }
}

void SignupDialog::validateUsername()
{
    QString text = ui->usernameLineEdit->text();

    // Definir una expresión regular para un nombre de usuario válido
    QRegularExpression usernameRegex("^[a-zA-Z0-9_-]{6,15}$");  // Entre 6 y 15 caracteres (letras, números, guion bajo, guion)

    QRegularExpressionValidator validator(usernameRegex);

    int pos = 0;  // Posición inicial para la validación
    QValidator::State state = validator.validate(text, pos);

    if (state == QValidator::Acceptable)
    {
        // Si es válido, muestra un mensaje positivo
        QString tickIconPath = ":/images/icons/greenTick.png";
        Utils::addIconToLineEdit(ui->usernameLineEdit, tickIconPath);
        ui->usernameLineEdit->setStyleSheet("color: green; border: 1px solid green;");
        Utils::hideLabel(ui->errorUsernameLabel);

        validUsername = true;
    }
    else
    {
        // Si es invalido, muestra un mensaje de error

        // El nombre de usuario debe contener entre 6 y 15 caracteres o dígitos sin espacios, pudiendo usar guiones o sub-guiones
        QString errorText = "El nombre de usuario debe tener entre 6 y 15 caracteres, solo letras, números, '_' o '-'";
        QString crossIconPath = ":/images/icons/redCross.png";
        Utils::showLabelWithText(ui->errorUsernameLabel, errorText);
        Utils::addIconToLineEdit(ui->usernameLineEdit, crossIconPath);
        ui->usernameLineEdit->setStyleSheet("color: red; border: 1px solid red;");

        validUsername = false;

        if(text.isEmpty())
        {
            ui->usernameLineEdit->setPlaceholderText("");
        }
    }
}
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
        QString tickIconPath = ":/images/icons/greenTick.png";
        Utils::addIconToLineEdit(ui->emailLineEdit, tickIconPath);
        ui->emailLineEdit->setStyleSheet("color: green; border: 1px solid green;");
        Utils::hideLabel(ui->errorEmailLabel);

        validEmail = true;
    }
    else
    {
        // Si el correo no es válido
        QString errorText = "Por favor introduce una dirección de correo válida";
        QString crossIconPath = ":/images/icons/redCross.png";
        Utils::showLabelWithText(ui->errorEmailLabel, errorText);
        Utils::addIconToLineEdit(ui->emailLineEdit, crossIconPath);
        ui->emailLineEdit->setStyleSheet("color: red; border: 1px solid red;");

        validEmail = false;

        if(email.isEmpty())
        {
            ui->emailLineEdit->setPlaceholderText("");
        }
    }
}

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
        QString tickIconPath = ":/images/icons/greenTick.png";
        Utils::addIconToLineEdit(ui->passwordLineEdit, tickIconPath);
        ui->passwordLineEdit->setStyleSheet("color: green; border: 1px solid green;");
        Utils::hideLabel(ui->errorPasswordLabel);

        validPassword = true;
    }
    else
    {
        // Si es invalido, muestra un mensaje de error

        // La contraseña contiene entre 8 y 20 caracteres, incorpora al menos una letra en mayúsculas y minúsculas, así como algún dígito y algún carácter especial (!@#$%&*()-+=)
        QString errorText = "La contraseña debe tener entre 8 y 20 caracteres, incluyendo mayúsculas, minúsculas, dígitos y caracteres especiales";
        QString crossIconPath = ":/images/icons/redCross.png";
        Utils::showLabelWithText(ui->errorPasswordLabel, errorText);
        Utils::addIconToLineEdit(ui->passwordLineEdit, crossIconPath);
        ui->passwordLineEdit->setStyleSheet("color: red; border: 1px solid red;");

        validPassword = false;
    }
}
void SignupDialog::validateConfirmPassword()
{
    QString password = ui->passwordLineEdit->text();
    QString confirmPassword = ui->confirmPasswordLineEdit->text();

    if (password == confirmPassword)
    {
        // Si las contraseñas coinciden
        QString tickIconPath = ":/images/icons/greenTick.png";
        Utils::addIconToLineEdit(ui->confirmPasswordLineEdit, tickIconPath);
        ui->confirmPasswordLineEdit->setStyleSheet("color: green; border: 1px solid green;");
        Utils::hideLabel(ui->errorConfirmPasswordLabel);

        validConfirmPassword = true;
    }
    else
    {
        // Si las contraseñas no coinciden
        QString errorText = "Las contraseñas no coinciden";
        QString crossIconPath = ":/images/icons/redCross.png";
        Utils::showLabelWithText(ui->errorConfirmPasswordLabel, errorText);
        Utils::addIconToLineEdit(ui->confirmPasswordLineEdit, crossIconPath);
        ui->confirmPasswordLineEdit->setStyleSheet("color: red; border: 1px solid red;");

        validConfirmPassword = false;
    }
}
