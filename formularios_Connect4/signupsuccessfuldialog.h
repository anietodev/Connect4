/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo define la clase SignupSuccessfulDialog, que representa una ventana
 * de diálogo para informar al usuario que el registro fue exitoso. Incluye funcionalidad
 * para cerrar la ventana y redirigir al usuario a la pantalla de inicio del juego.
 */

#ifndef SIGNUPSUCCESSFULDIALOG_H
#define SIGNUPSUCCESSFULDIALOG_H

#include <QDialog>

namespace Ui {
class SignupSuccessfulDialog;
}

class SignupSuccessfulDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SignupSuccessfulDialog(QWidget *parent = nullptr);
    ~SignupSuccessfulDialog();

private slots:
    void onPlayClicked();

private:
    Ui::SignupSuccessfulDialog *ui;
};

#endif // SIGNUPSUCCESSFULDIALOG_H
