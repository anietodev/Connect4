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
