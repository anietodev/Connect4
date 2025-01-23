/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo define la clase RememberPasswordEndDialog, que representa una ventana de diálogo
 * mostrada al finalizar exitosamente el proceso de recuperación de contraseña. Incluye un botón para redirigir
 * al usuario a la ventana de inicio de sesión.
 */

#ifndef REMEMBERPASSWORDENDDIALOG_H
#define REMEMBERPASSWORDENDDIALOG_H

#include <QDialog>

namespace Ui {
class RememberPasswordEndDialog;
}

class RememberPasswordEndDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RememberPasswordEndDialog(QWidget *parent = nullptr);
    ~RememberPasswordEndDialog();

private slots:
    void onLoginClicked();

private:
    Ui::RememberPasswordEndDialog *ui;
};

#endif // REMEMBERPASSWORDENDDIALOG_H
