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

private:
    Ui::SignupSuccessfulDialog *ui;
};

#endif // SIGNUPSUCCESSFULDIALOG_H
