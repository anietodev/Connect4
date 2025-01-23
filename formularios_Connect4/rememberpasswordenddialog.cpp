/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo implementa la lógica de la clase RememberPasswordEndDialog, que representa
 * una ventana final en el flujo de recuperación de contraseña. En esta ventana, se muestra una
 * confirmación de que la contraseña ha sido restablecida y se proporciona la opción de iniciar sesión.
 */

#include "utils.h"
#include "logindialog.h"
#include "rememberpasswordenddialog.h"
#include "ui_rememberpasswordenddialog.h"
#include <QMessageBox>
#include <QFile>

/**
 * @brief Constructor de la clase RememberPasswordEndDialog.
 *
 * Inicializa la interfaz de usuario y configura la ventana con un tamaño máximo, estilo personalizado,
 * y elementos iniciales, como la imagen de un candado. También conecta señales de botones con las
 * funciones correspondientes.
 *
 * @param parent Puntero al widget padre, por defecto es nullptr.
 */
RememberPasswordEndDialog::RememberPasswordEndDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RememberPasswordEndDialog)
{
    ui->setupUi(this);
    this->setMaximumSize(500, 400);

    // Cargar la hoja de estilos desde los recursos
    QFile file(":/estilos/rememberPasswordEndEstilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar estilos a toda la ventana
        file.close();
    }

    // Establecer el botón de iniciar sesión como predeterminado
    ui->loginButton->setDefault(true);

    // Configurar imagen del candado
    QString imagePath = ":/images/icons/openPadlock.png";
    Utils::setImage(ui->padlockImageLabel, imagePath, 40);

    // Conectar la señal del botón de iniciar sesión con la función correspondiente
    connect(ui->loginButton, &QPushButton::clicked, this, &RememberPasswordEndDialog::onLoginClicked);
}

/**
 * @brief Destructor de la clase RememberPasswordEndDialog.
 *
 * Libera la memoria asignada para la interfaz de usuario.
 */
RememberPasswordEndDialog::~RememberPasswordEndDialog()
{
    delete ui;
}

/**
 * @brief Maneja la acción de iniciar sesión cuando se hace clic en el botón.
 *
 * Cierra el diálogo actual y abre el diálogo de inicio de sesión (LoginDialog).
 */
void RememberPasswordEndDialog::onLoginClicked()
{
    // Cerrar el diálogo actual
    this->close();

    // Crear y mostrar LoginDialog
    LoginDialog loginDialog;
    loginDialog.exec();
}
