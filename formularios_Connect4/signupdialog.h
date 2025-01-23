/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo define la clase SignupDialog, que implementa la lógica y la interfaz de una ventana
 * de diálogo para registrar nuevos usuarios en la aplicación. La clase incluye funcionalidad para la validación
 * de datos como nombre de usuario, correo electrónico y contraseña, así como opciones para cargar imágenes de perfil.
 */

#ifndef SIGNUPDIALOG_H
#define SIGNUPDIALOG_H

#include <QDialog>
#include <QToolButton>
#include <QLineEdit>

namespace Ui {
class SignupDialog;
}

class SignupDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SignupDialog(QWidget * parent = nullptr);
    ~SignupDialog();

private slots:
    void onSignupClicked();
    void onLoginClicked();
    void on_uploadFile_clicked();
    void validateUsername();
    void validateEmail();
    void validatePassword();
    void validateConfirmPassword();
    void togglePasswordVisibility(QLineEdit * lineEdit);

private:
    Ui::SignupDialog * ui;
    bool validUsername;
    bool validEmail;
    bool validPassword;
    bool validConfirmPassword;
    QAction * togglePasswordAction;
    QAction * toggleConfirmPasswordAction;
};

#endif // SIGNUPDIALOG_H
