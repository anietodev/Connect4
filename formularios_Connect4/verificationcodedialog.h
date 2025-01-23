/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo define la clase VerificationCodeDialog, que representa una ventana
 * en nuestra aplicación para ingresar y verificar un código de verificación. Incluye funcionalidades para
 * validar el código, manejar errores y cambiar entre campos de entrada de manera fluida.
 */

#ifndef VERIFICATIONCODEDIALOG_H
#define VERIFICATIONCODEDIALOG_H

#include <QDialog>

namespace Ui {
class VerificationCodeDialog;
}

class VerificationCodeDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VerificationCodeDialog(QWidget *parent = nullptr);
    ~VerificationCodeDialog();

private slots:
    void onVerifyCodeClicked();
    void onErrorButtonClicked();
    void onNumberChanged();
    void onForwardClicked();

private:
    Ui::VerificationCodeDialog * ui;
    quint32 firstCodeNumber;
    quint32 secondCodeNumber;
    quint32 thirdCodeNumber;
    quint32 fourthCodeNumber;
    void generateRandomCode();
};

#endif // VERIFICATIONCODEDIALOG_H
