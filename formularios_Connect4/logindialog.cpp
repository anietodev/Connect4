#include "logindialog.h"
#include <QMessageBox>
#include "ui_logindialog.h"
#include <QFile>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(400,500);

    // Cargar la hoja de estilos
    QFile file(":/estilos/loginEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    // Establecer un tamaño fijo para los campos
    ui->usernameLineEdit->setFixedSize(200, 30);
    ui->passwordLineEdit->setFixedSize(200, 30);

    // Establecer campo de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);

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
