#include "utils.h"
#include "modifyuserdialog.h"
#include "ui_modifyuserdialog.h"
#include <QMessageBox>
#include <QFile>
#include <QFileDialog>
#include <QRegularExpression>
#include <QRegularExpressionValidator>


ModifyUserDialog::ModifyUserDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ModifyUserDialog)
    , validEmail(true)
    , validPassword(true)
{
    ui->setupUi(this);
    this->setMaximumSize(500,700);

    // Cargar la hoja de estilos
    QFile file(":/estilos/modifyUserEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    // Establecer un tamaño fijo para los campos
    ui->usernameLineEdit->setFixedSize(250, 30);
    ui->usernameLineEdit->setText("Pepe_Palotes24");
    ui->emailLineEdit->setFixedSize(250, 30);
    ui->emailLineEdit->setText("pepepalotes24@gmail.com");
    ui->passwordLineEdit->setFixedSize(250, 30);
    ui->passwordLineEdit->setMaxLength(20);
    ui->passwordLineEdit->setText("jaja2#");

    // Configurar el orden del tab
    ui->saveButton->setFocus();  // Establecer el primer widget (usernameLineEdit) con foco
    QWidget::setTabOrder(ui->emailLineEdit, ui->passwordLineEdit);
    QWidget::setTabOrder(ui->passwordLineEdit, ui->birthdateDateEdit);
    QWidget::setTabOrder(ui->birthdateDateEdit, ui->uploadFileButton);
    QWidget::setTabOrder(ui->uploadFileButton, ui->saveButton);
    QWidget::setTabOrder(ui->saveButton, ui->emailLineEdit);

    // Ocultar labels de error de los campos
    Utils::hideLabel(ui->errorEmailLabel);
    Utils::hideLabel(ui->errorPasswordLabel);

    // Configurar las labels de error para que el texto se ajuste al tamanyo de la label
    ui->errorEmailLabel->setWordWrap(true);
    ui->errorPasswordLabel->setWordWrap(true);

    // Establecer campos de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);

    // Establecer boton de guardar cambios como predeterminado
    ui->saveButton->setDefault(true);

    // CONFIGURAR ACCION OCULTAR/MOSTRAR CONTRASENYA
    togglePasswordAction = new QAction(ui->passwordLineEdit);
    ui->passwordLineEdit->addAction(togglePasswordAction, QLineEdit::TrailingPosition);
    togglePasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    togglePasswordAction->setToolTip("Mostrar/ocultar la contraseña");

    // CONFIGURAR BOTON UPLOAD
    QIcon icon(":/images/icons/upload-sign.svg");
    ui->uploadFileButton->setIcon(icon);

    // CONFIGURAR IMAGEN AVATAR
    QString imagePath = ":/images/avatars/default.png";

    // Establecer imagen del avatar por defecto
    Utils::setCircularImage(ui->avatarImageLabel, imagePath, 40);

    // Conectar la señal textChanged del QLineEdit al slot de validacion
    connect(ui->emailLineEdit, &QLineEdit::textChanged, this, &ModifyUserDialog::validateEmail);
    connect(ui->passwordLineEdit, &QLineEdit::textChanged, this, &ModifyUserDialog::validatePassword);

    // Conectar el botón de guardar cambios
    connect(ui->saveButton, &QPushButton::clicked, this, &ModifyUserDialog::onSaveClicked);

    // Conectar el botón a la función para seleccionar y cambiar la imagen
    connect(ui->uploadFileButton, &QPushButton::clicked, this, &ModifyUserDialog::on_uploadFile_clicked);

    // Conectar la accion del boton para cambiar el modo de la contrasenya
    connect(togglePasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->passwordLineEdit);
    });
}

ModifyUserDialog::~ModifyUserDialog()
{
    delete ui;
}

void ModifyUserDialog::onSaveClicked()
{
    if (validEmail && validPassword)
    {
        accept(); // Cierra el diálogo con resultado "Aceptado"
    }
    else
    {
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

        // Poner el foco en el primer campo invalido
        if(!validEmail)
        {
            ui->emailLineEdit->setFocus();
        }
        else if(!validPassword)
        {
            ui->passwordLineEdit->setFocus();
        }
    }
}

void ModifyUserDialog::on_uploadFile_clicked()
{
    // Abrir un cuadro de dialogo para seleccionar una imagen
    QString filePath = QFileDialog::getOpenFileName(this, "Seleccionar Imagen", "", "Imagenes (*.png *.jpg *.jpeg *.bmp)");

    // Si el usuario selecciona un archivo, actualizar el avatar
    if (!filePath.isEmpty())
    {
        Utils::setCircularImage(ui->avatarImageLabel, filePath, 40);
    }
}

void ModifyUserDialog::validateEmail()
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
    }
}

void ModifyUserDialog::validatePassword()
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

void ModifyUserDialog::togglePasswordVisibility(QLineEdit * lineEdit)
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
