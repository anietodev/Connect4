/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo implementa la lógica de la clase ModifyUserDialog, que representa una ventana
 * de la aplicación donde los usuarios pueden modificar su información personal, como nombre de usuario,
 * correo electrónico, contraseña, fecha de nacimiento y avatar. Incluye validación de los campos y
 * funcionalidad para subir una nueva imagen de perfil.
 */

#include "utils.h"
#include "modifyuserdialog.h"
#include "ui_modifyuserdialog.h"
#include <QMessageBox>
#include <QFile>
#include <QFileDialog>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

/**
 * @brief Constructor de la clase ModifyUserDialog.
 *
 * Inicializa la interfaz de usuario, establece un tamaño máximo para la ventana, carga hojas de estilo,
 * configura los widgets de entrada y conecta señales con sus correspondientes slots.
 *
 * @param parent Puntero al widget padre, por defecto es nullptr.
 */
ModifyUserDialog::ModifyUserDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ModifyUserDialog)
    , validEmail(true)
    , validPassword(true)
{
    ui->setupUi(this);

    // Establecer el tamaño máximo de la ventana
    this->setMaximumSize(500, 700);

    // Cargar la hoja de estilos desde los recursos
    QFile file(":/estilos/modifyUserEstilos.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet);
        file.close();
    }

    // Configurar los campos de texto con valores predeterminados
    ui->usernameLineEdit->setFixedSize(250, 30);
    ui->usernameLineEdit->setText("Pepe_Palotes24");
    ui->emailLineEdit->setFixedSize(250, 30);
    ui->emailLineEdit->setText("pepepalotes24@gmail.com");
    ui->passwordLineEdit->setFixedSize(250, 30);
    ui->passwordLineEdit->setMaxLength(20);
    ui->passwordLineEdit->setText("jaja2#");

    // Configurar el orden de tabulación entre widgets
    ui->saveButton->setFocus();
    QWidget::setTabOrder(ui->emailLineEdit, ui->passwordLineEdit);
    QWidget::setTabOrder(ui->passwordLineEdit, ui->birthdateDateEdit);
    QWidget::setTabOrder(ui->birthdateDateEdit, ui->uploadFileButton);
    QWidget::setTabOrder(ui->uploadFileButton, ui->saveButton);
    QWidget::setTabOrder(ui->saveButton, ui->emailLineEdit);

    // Ocultar inicialmente los mensajes de error
    Utils::hideLabel(ui->errorEmailLabel);
    Utils::hideLabel(ui->errorPasswordLabel);

    // Configurar las etiquetas de error para que el texto se ajuste automáticamente
    ui->errorEmailLabel->setWordWrap(true);
    ui->errorPasswordLabel->setWordWrap(true);

    // Configurar el campo de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);

    // Establecer el botón de guardar como predeterminado
    ui->saveButton->setDefault(true);

    // Configurar acción para mostrar/ocultar la contraseña
    togglePasswordAction = new QAction(ui->passwordLineEdit);
    ui->passwordLineEdit->addAction(togglePasswordAction, QLineEdit::TrailingPosition);
    togglePasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    togglePasswordAction->setToolTip("Mostrar/ocultar la contraseña");

    // Configurar botón para subir archivos
    QIcon icon(":/images/icons/upload-sign.svg");
    ui->uploadFileButton->setIcon(icon);

    // Configurar la imagen del avatar por defecto
    QString imagePath = ":/images/avatars/default.png";
    Utils::setCircularImage(ui->avatarImageLabel, imagePath, 40);

    // Conectar señales para validar entradas
    connect(ui->emailLineEdit, &QLineEdit::textChanged, this, &ModifyUserDialog::validateEmail);
    connect(ui->passwordLineEdit, &QLineEdit::textChanged, this, &ModifyUserDialog::validatePassword);

    // Conectar el botón de guardar cambios
    connect(ui->saveButton, &QPushButton::clicked, this, &ModifyUserDialog::onSaveClicked);

    // Conectar el botón para seleccionar y cambiar la imagen de perfil
    connect(ui->uploadFileButton, &QPushButton::clicked, this, &ModifyUserDialog::on_uploadFile_clicked);

    // Conectar la acción para alternar la visibilidad de la contraseña
    connect(togglePasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->passwordLineEdit);
    });
}

/**
 * @brief Destructor de la clase ModifyUserDialog.
 *
 * Libera los recursos asignados a la interfaz de usuario.
 */
ModifyUserDialog::~ModifyUserDialog()
{
    delete ui;
}

/**
 * @brief Slot que se ejecuta al hacer clic en el botón de guardar cambios.
 *
 * Valida los campos de entrada (correo y contraseña). Si los datos son válidos, cierra el diálogo con
 * un resultado de aceptación. Si no, muestra los mensajes de error correspondientes.
 */
void ModifyUserDialog::onSaveClicked()
{
    if (validEmail && validPassword)
    {
        accept();  // Cierra el diálogo con resultado "Aceptado"
    }
    else
    {
        // Mostrar mensajes de error si algún campo es inválido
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

        // Poner el foco en el primer campo inválido
        if (!validEmail)
        {
            ui->emailLineEdit->setFocus();
        }
        else if (!validPassword)
        {
            ui->passwordLineEdit->setFocus();
        }
    }
}

/**
 * @brief Slot para manejar la selección de una nueva imagen de avatar.
 *
 * Abre un cuadro de diálogo para seleccionar una imagen. Si el usuario selecciona un archivo válido,
 * actualiza la imagen del avatar en la interfaz.
 */
void ModifyUserDialog::on_uploadFile_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Seleccionar Imagen", "", "Imágenes (*.png *.jpg *.jpeg *.bmp)");

    if (!filePath.isEmpty())
    {
        Utils::setCircularImage(ui->avatarImageLabel, filePath, 40);
    }
}

/**
 * @brief Valida el campo de correo electrónico.
 *
 * Comprueba si el correo cumple con una expresión regular válida. Cambia el estilo del campo según el resultado.
 */
void ModifyUserDialog::validateEmail()
{
    QString email = ui->emailLineEdit->text();
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    QRegularExpressionValidator validator(emailRegex);

    int pos = 0;
    QValidator::State state = validator.validate(email, pos);

    if (state == QValidator::Acceptable)
    {
        ui->emailLineEdit->setStyleSheet("color: green; border: 2px solid green;");
        Utils::hideLabel(ui->errorEmailLabel);
        validEmail = true;
    }
    else
    {
        QString errorText = "Por favor introduce una dirección de correo válida";
        Utils::showLabelWithText(ui->errorEmailLabel, errorText);
        ui->emailLineEdit->setStyleSheet("color: red; border: 2px solid red;");
        validEmail = false;
    }
}

/**
 * @brief Valida el campo de contraseña.
 *
 * Comprueba si la contraseña cumple con los requisitos mínimos: longitud, letras mayúsculas y minúsculas,
 * dígitos y caracteres especiales.
 */
void ModifyUserDialog::validatePassword()
{
    QString text = ui->passwordLineEdit->text();
    QRegularExpression passwordRegex("^(?=.*[a-z])(?=.*[A-Z])(?=.*\\d)(?=.*[!@#$%&*()\\-+=]).{8,20}$");
    QRegularExpressionValidator validator(passwordRegex);

    int pos = 0;
    QValidator::State state = validator.validate(text, pos);

    if (state == QValidator::Acceptable)
    {
        ui->passwordLineEdit->setStyleSheet("color: green; border: 2px solid green;");
        Utils::hideLabel(ui->errorPasswordLabel);
        validPassword = true;
    }
    else
    {
        QString errorText = "La contraseña debe tener entre 8 y 20 caracteres, incluyendo mayúsculas, minúsculas, dígitos y caracteres especiales";
        Utils::showLabelWithText(ui->errorPasswordLabel, errorText);
        ui->passwordLineEdit->setStyleSheet("color: red; border: 2px solid red;");
        validPassword = false;
    }
}

/**
 * @brief Alterna la visibilidad del texto en un campo de contraseña.
 *
 * Cambia entre mostrar y ocultar los caracteres en el campo de entrada.
 *
 * @param lineEdit Puntero al campo de texto que se desea modificar.
 */
void ModifyUserDialog::togglePasswordVisibility(QLineEdit * lineEdit)
{
    if (!lineEdit) return;

    if (lineEdit->echoMode() == QLineEdit::Password)
    {
        lineEdit->setEchoMode(QLineEdit::Normal);
        Utils::addIconToLineEdit(lineEdit, ":/images/icons/eye_open.png");
    }
    else
    {
        lineEdit->setEchoMode(QLineEdit::Password);
        Utils::addIconToLineEdit(lineEdit, ":/images/icons/eye_closed.png");
    }
}
