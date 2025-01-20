#include "rememberpassworddialog.h"
#include "ui_rememberpassworddialog.h"
#include <QFile>

RememberPasswordDialog::RememberPasswordDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RememberPasswordDialog)
{
    ui->setupUi(this);

    this->setMaximumSize(400,500);

    // Cargar la hoja de estilos
    QFile file(":/estilos/rememberPasswordEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    // Establecer un tamaño fijo para los campos
    //ui->usernameLineEdit_2->setPlaceholderText("Ingresa tu Nombre de Usuario");
    ui->usernameLineEdit_2->setFixedSize(250, 30);
    ui->emailLineEdit->setFixedSize(250, 30);



}

RememberPasswordDialog::~RememberPasswordDialog()
{
    delete ui;
}
