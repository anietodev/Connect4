#include "utils.h"
#include "modifyuserdialog.h"
#include "ui_modifyuserdialog.h"
#include <QMessageBox>
#include <QFile>

ModifyUserDialog::ModifyUserDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ModifyUserDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(500,700);

    // Establecer un tamaño fijo para los campos
    ui->usernameLineEdit->setFixedSize(250, 30);
    ui->usernameLineEdit->setText("Pepe_Palotes24");
    ui->emailLineEdit->setFixedSize(250, 30);
    ui->emailLineEdit->setText("pepepalotes24@gmail.com");
    ui->passwordLineEdit->setFixedSize(250, 30);

    // Establecer campos de contraseña para ocultar caracteres
    ui->passwordLineEdit->setEchoMode(QLineEdit::Password);

    // Cargar la hoja de estilos
    QFile file(":/estilos/modifyUserEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    // CONFIGURAR BOTONES DE INFORMACION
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
}

ModifyUserDialog::~ModifyUserDialog()
{
    delete ui;
}
