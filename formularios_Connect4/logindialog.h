/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo define la clase LoginDialog, que gestiona la ventana de inicio de sesión
 * de la aplicación. Permite a los usuarios iniciar sesión, acceder al registro de nuevos usuarios y
 * recuperar contraseñas olvidadas. También incluye validación de campos y opciones de visibilidad de contraseñas.
 */

#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

private slots:
    void onLoginClicked();
    void onSignupClicked();
    void onForgotPasswordClicked();
    void onErrorButtonClicked();
    void togglePasswordVisibility(QLineEdit * lineEdit);

private:
    Ui::LoginDialog * ui;
    bool validUsername();
    bool validPassword();
    QAction * togglePasswordAction;

};

#endif // LOGINDIALOG_H
