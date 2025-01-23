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

    // Cargar la hoja de estilos
    QFile file(":/estilos/signupEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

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

    // Configurar el orden del tab
    ui->usernameLineEdit->setFocus();  // Establecer el primer widget (usernameLineEdit) con foco
    QWidget::setTabOrder(ui->usernameLineEdit, ui->emailLineEdit); // El foco va de usernameLineEdit a emailLineEdit
    QWidget::setTabOrder(ui->emailLineEdit, ui->passwordLineEdit);
    QWidget::setTabOrder(ui->passwordLineEdit, ui->confirmPasswordLineEdit);
    QWidget::setTabOrder(ui->confirmPasswordLineEdit, ui->birthdateDateEdit);
    QWidget::setTabOrder(ui->birthdateDateEdit, ui->uploadFileButton);
    QWidget::setTabOrder(ui->uploadFileButton, ui->signupButton);
    QWidget::setTabOrder(ui->signupButton, ui->loginButton);


    // Ocultar labels de error de los campos
    Utils::hideLabel(ui->errorUsernameLabel);
    Utils::hideLabel(ui->errorEmailLabel);
    Utils::hideLabel(ui->errorPasswordLabel);
    Utils::hideLabel(ui->errorConfirmPasswordLabel);

    // Configurar las labels de error para que el texto se ajuste al tamanyo de la label
    ui->errorUsernameLabel->setWordWrap(true);
    ui->errorEmailLabel->setWordWrap(true);
    ui->errorPasswordLabel->setWordWrap(true);
    ui->errorConfirmPasswordLabel->setWordWrap(true);

    // Establecer campos de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);
    ui->confirmPasswordLineEdit->setEchoMode(QLineEdit::Password);

    // Establecer boton de registrarse como predeterminado
    ui->signupButton->setDefault(true);

    // CONFIGURAR ACCION OCULTAR/MOSTRAR CONTRASENYA
    togglePasswordAction = new QAction(ui->passwordLineEdit);
    ui->passwordLineEdit->addAction(togglePasswordAction, QLineEdit::TrailingPosition);
    togglePasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    togglePasswordAction->setToolTip("Mostrar/ocultar la contraseña");

    toggleConfirmPasswordAction = new QAction(ui->confirmPasswordLineEdit);
    ui->confirmPasswordLineEdit->addAction(toggleConfirmPasswordAction, QLineEdit::TrailingPosition);
    toggleConfirmPasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    toggleConfirmPasswordAction->setToolTip("Mostrar/ocultar la contraseña");


    // CONFIGURAR BOTON UPLOAD
    QIcon icon(":/images/icons/upload-sign.svg");
    ui->uploadFileButton->setIcon(icon);


    // CONFIGURAR IMAGEN AVATAR
    QString imagePath = ":/images/avatars/default.png";

    // Establecer imagen del avatar por defecto
    Utils::setCircularImage(ui->avatarImageLabel, imagePath, 40);


    // Conectar la señal textChanged del QLineEdit al slot de validacion
    connect(ui->usernameLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateUsername);
    connect(ui->emailLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateEmail);
    connect(ui->passwordLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validatePassword);
    connect(ui->confirmPasswordLineEdit, &QLineEdit::textChanged, this, &SignupDialog::validateConfirmPassword);

    // Conectar el botón de registrarse
    connect(ui->signupButton, &QPushButton::clicked, this, &SignupDialog::onSignupClicked);

    // Conectar el botón a la función para seleccionar y cambiar la imagen
    connect(ui->uploadFileButton, &QPushButton::clicked, this, &SignupDialog::on_uploadFile_clicked);

    // Conectar la accion del boton para cambiar el modo de la contrasenya
    connect(togglePasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->passwordLineEdit);
    });

    // Conectar la accion del boton para cambiar el modo de la contrasenya
    connect(toggleConfirmPasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->confirmPasswordLineEdit);
    });

    // Conectar la señal del botón a la función que abre LoginDialog
    connect(ui->loginButton, &QPushButton::clicked, this, &SignupDialog::onLoginClicked);
}

SignupDialog::~SignupDialog()
{
    delete ui;
}

void SignupDialog::onSignupClicked()
{
    if (validUsername && validEmail && validPassword && validConfirmPassword)
    {
        // Cerrar el dialogo actual
        this->close();

        // Crear y mostrar SignupSuccessfulDialog
        SignupSuccessfulDialog signupSuccessfulDialog;
        signupSuccessfulDialog.exec();
    }
    else
    {
        if(ui->usernameLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere nombre de usuario";
            Utils::showLabelWithText(ui->errorUsernameLabel, errorText);
            ui->usernameLineEdit->setStyleSheet("color: red; border: 2px solid red;");

            validUsername = false;
        }
        if(ui->emailLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere correo electrónico";
            Utils::showLabelWithText(ui->errorEmailLabel, errorText);
            ui->emailLineEdit->setStyleSheet("color: red; border: 2px solid red;");

            validEmail = false;
        }
        if(ui->passwordLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere contraseña";
            Utils::showLabelWithText(ui->errorPasswordLabel, errorText);
            ui->passwordLineEdit->setStyleSheet("color: red; border: 2px solid red;");

            validPassword = false;
        }
        if(ui->confirmPasswordLineEdit->text().isEmpty())
        {
            QString errorText = "Se requiere confirmar contraseña";
            Utils::showLabelWithText(ui->errorConfirmPasswordLabel, errorText);
            ui->confirmPasswordLineEdit->setStyleSheet("color: red; border: 2px solid red;");

            validConfirmPassword = false;
        }

        // Poner el foco en el primer campo invalido
        if(!validUsername)
        {
            ui->usernameLineEdit->setFocus();
        }
        else if(!validEmail)
        {
            ui->emailLineEdit->setFocus();
        }
        else if(!validPassword)
        {
            ui->passwordLineEdit->setFocus();
        }
        else if(!validConfirmPassword)
        {
            ui->confirmPasswordLineEdit->setFocus();
        }
    }
}

void SignupDialog::onLoginClicked()
{
    // Cerrar el dialogo actual
    this->close();

    // Crear y mostrar LoginDialog
    LoginDialog loginDialog;
    loginDialog.exec();
}


void SignupDialog::on_uploadFile_clicked()
{
    // Abrir un cuadro de dialogo para seleccionar una imagen
    QString filePath = QFileDialog::getOpenFileName(this, "Seleccionar Imagen", "", "Imagenes (*.png *.jpg *.jpeg *.bmp)");

    // Si el usuario selecciona un archivo, actualizar el avatar
    if (!filePath.isEmpty())
    {
        Utils::setCircularImage(ui->avatarImageLabel, filePath, 40);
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
        //Utils::addIconToLineEdit(ui->usernameLineEdit, tickIconPath);
        ui->usernameLineEdit->setStyleSheet("color: green; border: 2px solid green;");
        Utils::hideLabel(ui->errorUsernameLabel);

        validUsername = true;
    }
    else
    {
        // Si es invalido, muestra un mensaje de error

        // El nombre de usuario debe contener entre 6 y 15 caracteres o dígitos sin espacios, pudiendo usar guiones o sub-guiones
        QString errorText = "El nombre de usuario debe tener entre 6 y 15 caracteres, solo letras, números, '_' o '-'";
        Utils::showLabelWithText(ui->errorUsernameLabel, errorText); 
        ui->usernameLineEdit->setStyleSheet("color: red; border: 2px solid red;");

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

void SignupDialog::togglePasswordVisibility(QLineEdit * lineEdit)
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
