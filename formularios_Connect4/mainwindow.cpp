#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logindialog.h"
#include "signupdialog.h"
#include "signupsuccessfuldialog.h"
#include "rememberpassworddialog.h"
#include "verificationcodedialog.h"
#include "rememberpasswordenddialog.h"
#include "modifyuserdialog.h"
#include <QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    /*
    // Cargar la hoja de estilos
    QFile file(":/estilos/estilos.qss"); // Si está en recursos (.qrc)
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QString::fromUtf8(file.readAll());
        this->setStyleSheet(styleSheet); // Aplicar a toda la aplicación
        file.close();
    }
    */


    // Mostrar el diálogo de inicio de sesión al inicio
    ModifyUserDialog modifyUserDialog(this);
    if (modifyUserDialog.exec() != QDialog::Accepted) {
        // Si no se autentica, cerramos la aplicación
        close();
    }


    // Mostrar el diálogo de inicio de sesión al inicio
    RememberPasswordEndDialog rememberPasswordEndDialog(this);
    if (rememberPasswordEndDialog.exec() != QDialog::Accepted) {
        // Si no se autentica, cerramos la aplicación
        close();
    }


    // Mostrar el diálogo de inicio de sesión al inicio
    VerificationCodeDialog verificationCodeDialog(this);
    if (verificationCodeDialog.exec() != QDialog::Accepted) {
        // Si no se autentica, cerramos la aplicación
        close();
    }


    // Mostrar el diálogo de inicio de sesión al inicio
    RememberPasswordDialog rememberPasswordDialog(this);
    if (rememberPasswordDialog.exec() != QDialog::Accepted) {
        // Si no se autentica, cerramos la aplicación
        close();
    }


    // Mostrar el diálogo de inicio de sesión al inicio
    SignupSuccessfulDialog signupSuccessfulDialog(this);
    if (signupSuccessfulDialog.exec() != QDialog::Accepted) {
        // Si no se autentica, cerramos la aplicación
        close();
    }


    // Mostrar el diálogo de inicio de sesión al inicio
    SignupDialog signupDialog(this);
    if (signupDialog.exec() != QDialog::Accepted) {
        // Si no se autentica, cerramos la aplicación
        close();
    }


    // Mostrar el diálogo de inicio de sesión al inicio
    LoginDialog loginDialog(this);
    if (loginDialog.exec() != QDialog::Accepted) {
        // Si no se autentica, cerramos la aplicación
        close();
    }

}

MainWindow::~MainWindow() {
    delete ui;
}
