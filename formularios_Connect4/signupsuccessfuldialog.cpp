/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo implementa la lógica de la clase SignupSuccessfulDialog, que representa una ventana
 * de diálogo mostrada después de que un usuario se registra con éxito. Esta ventana permite al usuario
 * configurar un avatar y acceder al juego directamente mediante un botón.
 */

#include "utils.h"
#include "signupsuccessfuldialog.h"
#include "ui_signupsuccessfuldialog.h"
#include <QMessageBox>
#include <QFile>

/**
 * @brief Constructor de la clase SignupSuccessfulDialog.
 * @param parent Puntero al widget padre (opcional, por defecto nullptr).
 */
SignupSuccessfulDialog::SignupSuccessfulDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SignupSuccessfulDialog)
{
    ui->setupUi(this);

    // Configurar el tamaño máximo de la ventana
    this->setMaximumSize(500, 400);

    // Cargar la hoja de estilos desde un recurso externo
    QFile file(":/estilos/signupSuccesfulEstilos.qss"); // Ruta al archivo de estilos en los recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar la hoja de estilos a toda la ventana
        file.close();
    }

    // Configurar el botón "Jugar" como predeterminado
    ui->playButton->setDefault(true);

    // Configuración de la imagen de avatar por defecto
    QString imagePath = ":/images/avatars/default.png";

    // Establecer la imagen circular en la etiqueta de avatar
    Utils::setCircularImage(ui->avatarImageLabel, imagePath, 60);

    // Conectar la señal del botón "Jugar" al método que maneja su acción
    connect(ui->playButton, &QPushButton::clicked, this, &SignupSuccessfulDialog::onPlayClicked);
}

/**
 * @brief Destructor de la clase SignupSuccessfulDialog.
 * Libera la memoria asociada a la interfaz de usuario.
 */
SignupSuccessfulDialog::~SignupSuccessfulDialog()
{
    delete ui;
}

/**
 * @brief Slot llamado cuando se presiona el botón "Jugar".
 * Este método cierra el diálogo y devuelve el resultado "Aceptado".
 */
void SignupSuccessfulDialog::onPlayClicked()
{
    accept(); // Cierra el diálogo con el estado QDialog::Accepted
}
