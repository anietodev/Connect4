#include "rememberpassworddialog.h"
#include "signupdialog.h"
#include "logindialog.h"
#include "utils.h"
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
    ui->usernameLineEdit->setMaxLength(15);
    ui->passwordLineEdit->setFixedSize(200, 30);
    ui->passwordLineEdit->setMaxLength(20);

    // Configurar el orden del tab
    ui->usernameLineEdit->setFocus();  // Establecer el primer widget (usernameLineEdit) con foco
    QWidget::setTabOrder(ui->usernameLineEdit, ui->passwordLineEdit); // El foco va de usernameLineEdit a emailLineEdit
    QWidget::setTabOrder(ui->passwordLineEdit, ui->forgotPasswordButton);
    QWidget::setTabOrder(ui->forgotPasswordButton, ui->loginButton);
    QWidget::setTabOrder(ui->loginButton, ui->signupButton);
    QWidget::setTabOrder(ui->signupButton, ui->usernameLineEdit);
    QWidget::setTabOrder(ui->errorButton, ui->usernameLineEdit);


    // Ocultar mensaje de error
    ui->errorFrame->setVisible(false);

    // Configurar la label de error para que el texto se ajuste al tamanyo de la label
    ui->errorLabel->setWordWrap(true);

    // Establecer campo de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);

    // Establecer boton de iniciar sesion como predeterminado
    ui->loginButton->setDefault(true);

    // CONFIGURAR ACCION OCULTAR/MOSTRAR CONTRASENYA
    togglePasswordAction = new QAction(ui->passwordLineEdit);
    ui->passwordLineEdit->addAction(togglePasswordAction, QLineEdit::TrailingPosition);
    togglePasswordAction->setIcon(QIcon(":/images/icons/eye_closed.png"));
    togglePasswordAction->setToolTip("Mostrar/ocultar la contraseña");

    // Conectar el botón de inicio de sesión
    connect(ui->loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);

    // Conectar el botón de registrarse
    connect(ui->signupButton, &QPushButton::clicked, this, &LoginDialog::onSignupClicked);

    // Conectar el botón de contrasenya olvidada
    connect(ui->forgotPasswordButton, &QPushButton::clicked, this, &LoginDialog::onForgotPasswordClicked);

    // Conectar el botón del mensaje de error
    connect(ui->errorButton, &QPushButton::clicked, this, &LoginDialog::onErrorButtonClicked);

    // Conectar la accion del boton para cambiar el modo de la contrasenya
    connect(togglePasswordAction, &QAction::triggered, this, [this]() {
        togglePasswordVisibility(ui->passwordLineEdit);
    });
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::onLoginClicked()
{
    if (validUsername() && validPassword())
    {
        // Ocultar mensaje de error si estuviese visible
        ui->errorFrame->setVisible(false);

        accept(); // Cierra el diálogo con resultado "Aceptado"
    }
    else
    {
        ui->errorFrame->setVisible(true);
        ui->errorButton->setFocus();
    }
}

void LoginDialog::onSignupClicked()
{
    // Ocultar mensaje de error si estuviese visible
    ui->errorFrame->setVisible(false);

    // Cerrar el dialogo actual
    this->close();

    // Crear y mostrar SignupDialog
    SignupDialog signupDialog;
    signupDialog.exec();
}

void LoginDialog::onForgotPasswordClicked()
{
    // Ocultar mensaje de error si estuviese visible
    ui->errorFrame->setVisible(false);

    // Cerrar el dialogo actual
    this->close();

    // Crear y mostrar RememberPasswordDialog
    RememberPasswordDialog rememberPasswordDialog;
    rememberPasswordDialog.exec();
}

void LoginDialog::onErrorButtonClicked()
{
    ui->errorFrame->setVisible(false);
}

void LoginDialog::togglePasswordVisibility(QLineEdit * lineEdit)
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


bool LoginDialog::validUsername()
{
    QString username = ui->usernameLineEdit->text();

    return true;
}

bool LoginDialog::validPassword()
{
    QString password = ui->passwordLineEdit->text();

    return true;
}
