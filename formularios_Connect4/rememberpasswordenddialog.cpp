#include "utils.h"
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

    // CONFIGURAR IMAGEN CANDADO
    QString imagePath = ":/images/icons/openPadlock.png";
    Utils::setImage(ui->padlockImageLabel, imagePath, 40);

}

RememberPasswordEndDialog::~RememberPasswordEndDialog()
{
    delete ui;
}
