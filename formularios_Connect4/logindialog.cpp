#include "logindialog.h"
#include <QMessageBox>
#include "ui_logindialog.h"

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);

    // Establecer un tamaño fijo para los campos
    ui->usernameLineEdit->setFixedSize(200, 30);
    ui->passwordLineEdit->setFixedSize(200, 30);

    // Conectar el botón de inicio de sesión
    connect(ui->loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::onLoginClicked()
{
    QString username = ui->usernameLineEdit->text();
    QString password = ui->passwordLineEdit->text();

    if (username == "admin" && password == "1234")
    {
        authenticated = true;
        accept(); // Cierra el diálogo con resultado "Aceptado"
    }
    else
    {
        QMessageBox::warning(this, "Inicio de sesión", "Usuario o contraseña incorrectos.");
        authenticated = false;
    }
}

bool LoginDialog::isAuthenticated() const
{
    return authenticated;
}
