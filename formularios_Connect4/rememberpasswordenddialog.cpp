#include "utils.h"
#include "logindialog.h"
#include "rememberpasswordenddialog.h"
#include "ui_rememberpasswordenddialog.h"
#include <QMessageBox>
#include <QFile>

RememberPasswordEndDialog::RememberPasswordEndDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RememberPasswordEndDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(500,400);

    // Cargar la hoja de estilos
    QFile file(":/estilos/rememberPasswordEndEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    // Establecer boton de iniciar sesion como predeterminado
    ui->loginButton->setDefault(true);

    // CONFIGURAR IMAGEN CANDADO
    QString imagePath = ":/images/icons/openPadlock.png";
    Utils::setImage(ui->padlockImageLabel, imagePath, 40);

    // Conectar la señal del botón a la función que abre Dialog2
    connect(ui->loginButton, &QPushButton::clicked, this, &RememberPasswordEndDialog::onLoginClicked);

}

RememberPasswordEndDialog::~RememberPasswordEndDialog()
{
    delete ui;
}

void RememberPasswordEndDialog::onLoginClicked()
{
    // Cerrar el dialogo actual
    this->close();

    // Crear y mostrar LoginDialog
    LoginDialog loginDialog;
    loginDialog.exec();
}
