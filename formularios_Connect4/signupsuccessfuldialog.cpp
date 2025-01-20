#include "utils.h"
#include "signupsuccessfuldialog.h"
#include "ui_signupsuccessfuldialog.h"
#include <QMessageBox>
#include <QFile>

SignupSuccessfulDialog::SignupSuccessfulDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SignupSuccessfulDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(500,400);

    // Cargar la hoja de estilos
    QFile file(":/estilos/signupSuccesfulEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }

    // CONFIGURAR IMAGEN AVATAR
    QString imagePath = ":/images/avatars/default.png";

    // Establecer imagen del avatar por defecto
    Utils::setCircularImage(ui->avatarImageLabel, imagePath, 60);
}

SignupSuccessfulDialog::~SignupSuccessfulDialog()
{
    delete ui;
}
