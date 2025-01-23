/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo define la clase RememberPasswordDialog, que gestiona una ventana de diálogo para
 * la recuperación de contraseñas en la aplicación. Incluye campos para ingresar el nombre de usuario y correo
 * electrónico, validación de entradas y envío de un código de verificación.
 */

#ifndef REMEMBERPASSWORDDIALOG_H
#define REMEMBERPASSWORDDIALOG_H

#include <QDialog>

namespace Ui {
class RememberPasswordDialog;
}

class RememberPasswordDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RememberPasswordDialog(QWidget *parent = nullptr);
    ~RememberPasswordDialog();

private slots:
    void onSendCodeClicked();
    void onErrorButtonClicked();

private:
    Ui::RememberPasswordDialog * ui;
    bool validUsername();
    bool validEmail();
};

#endif // REMEMBERPASSWORDDIALOG_H
