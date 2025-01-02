#include "signupdialog.h"
#include "ui_signupdialog.h"

SignupDialog::SignupDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SignupDialog)
{
    ui->setupUi(this);

    ui->usernameToolButton->setIcon(QIcon(":/icons/infoIcon.png")); // Ruta al recurso
    //ui->usernameToolButton->setIconSize(QSize(16, 16));
    ui->usernameToolButton->setToolTip("El nombre de usuario debe contener entre 6 y 15 caracteres o dígitos sin espacios, pudiendo usar guiones o sub-guiones");
    ui->usernameToolButton->setToolButtonStyle(Qt::ToolButtonIconOnly);
    //ui->usernameToolButton->setStyleSheet("QToolButton { border: none; background: transparent; padding: 0px; }");

    ui->passwordToolButton->setIcon(QIcon(":/icons/infoIcon.png")); // Ruta al recurso
    //ui->passwordToolButton->setIconSize(QSize(16, 16));
    ui->passwordToolButton->setToolTip("La contraseña contiene entre 8 y 20 caracteres, incorpora al menos una letra en mayúsculas y minúsculas, así como algún dígito y algún carácter especial (!@#$%&*()-+=)");
    ui->passwordToolButton->setToolButtonStyle(Qt::ToolButtonIconOnly);

    // Conectar el botón de inicio de sesión
    connect(ui->loginButton, &QPushButton::clicked, this, &SignupDialog::onSignupClicked);
}

SignupDialog::~SignupDialog()
{
    delete ui;
}

void SignupDialog::onSignupClicked()
{
    QString username = ui->usernameLineEdit->text();
    QString password = ui->passwordLineEdit->text();

    if (username == "admin" && password == "1234")
    {
        //authenticated = true;
        accept(); // Cierra el diálogo con resultado "Aceptado"
    }
    else
    {
        //QMessageBox::warning(this, "Inicio de sesión", "Usuario o contraseña incorrectos.");
        //authenticated = false;
    }
}
