#include "utils.h"
#include "verificationcodedialog.h"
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
    ui->usernameLineEdit->setFixedSize(250, 30);
    ui->usernameLineEdit->setMaxLength(15);
    ui->emailLineEdit->setFixedSize(250, 30);

    // Configurar el orden del tab
    ui->usernameLineEdit->setFocus();  // Establecer el primer widget (usernameLineEdit) con foco
    QWidget::setTabOrder(ui->usernameLineEdit, ui->emailLineEdit); // El foco va de usernameLineEdit a emailLineEdit
    QWidget::setTabOrder(ui->emailLineEdit, ui->sendCodeButton);
    QWidget::setTabOrder(ui->sendCodeButton, ui->usernameLineEdit);
    QWidget::setTabOrder(ui->errorButton, ui->usernameLineEdit);

    // Ocultar mensaje de error
    ui->errorFrame->setVisible(false);

    // Configurar la label de error para que el texto se ajuste al tamanyo de la label
    ui->errorLabel->setWordWrap(true);

    // Establecer boton de enviar codigo como predeterminado
    ui->sendCodeButton->setDefault(true);

    // Conectar el botón de enviar codigo
    connect(ui->sendCodeButton, &QPushButton::clicked, this, &RememberPasswordDialog::onSendCodeClicked);

    // Conectar el botón para cerrar mensaje de error
    connect(ui->errorButton, &QPushButton::clicked, this, &RememberPasswordDialog::onErrorButtonClicked);
}

RememberPasswordDialog::~RememberPasswordDialog()
{
    delete ui;
}

void RememberPasswordDialog::onSendCodeClicked()
{
    if (validUsername() && validEmail())
    {
        // Ocultar mensaje de error si estuviese visible
        ui->errorFrame->setVisible(false);

        // Cerrar el dialogo actual
        this->close();

        // Crear y mostrar VerificationCodeDialog
        VerificationCodeDialog verificationCodeDialog;
        verificationCodeDialog.exec();
    }
    else
    {
        ui->errorFrame->setVisible(true);
        ui->errorButton->setFocus();
    }
}

void RememberPasswordDialog::onErrorButtonClicked()
{
    ui->errorFrame->setVisible(false);
}

bool RememberPasswordDialog::validUsername()
{
    QString text = ui->usernameLineEdit->text();

    if(text.isEmpty())
    {
        return false;
    }

    //if (searchUsername(text))
    if(true)
    {
        // Si es un usuario existente
        return true;
    }
    else
    {
        // Si no es un usuario existente
        return false;
    }
}

bool RememberPasswordDialog::validEmail()
{
    QString text = ui->emailLineEdit->text();

    if(text.isEmpty())
    {
        return false;
    }

    //if (searchEmail(text))
    if(true)
    {
        // Si el email coincide con el del usuario indicado
        return true;
    }
    else
    {
        // Si no coincide
        return false;
    }
}
