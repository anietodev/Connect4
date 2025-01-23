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
