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
