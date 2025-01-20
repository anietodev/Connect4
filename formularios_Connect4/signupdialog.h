#ifndef SIGNUPDIALOG_H
#define SIGNUPDIALOG_H

#include <QDialog>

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
    void validateUsername();
    void validateEmail();
    void validatePassword();
    void validateConfirmPassword();

private:
    Ui::SignupDialog * ui;
    bool validUsername;
    bool validEmail;
    bool validPassword;
    bool validConfirmPassword;
};

#endif // SIGNUPDIALOG_H
