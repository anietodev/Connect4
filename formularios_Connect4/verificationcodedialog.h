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

private:
    Ui::VerificationCodeDialog *ui;
};

#endif // VERIFICATIONCODEDIALOG_H
