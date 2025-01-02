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

    bool isValidUsername() const;
    bool isValidPassword() const;
    bool isValidEmail() const;
    bool isValidBirthDate() const;

private slots:
    void onSignupClicked();

private:
    Ui::SignupDialog * ui;
};

#endif // SIGNUPDIALOG_H
