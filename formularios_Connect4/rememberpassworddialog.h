#ifndef REMEMBERPASSWORDDIALOG_H
#define REMEMBERPASSWORDDIALOG_H

#include <QDialog>

namespace Ui {
class RememberPasswordDialog;
}

class RememberPasswordDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RememberPasswordDialog(QWidget *parent = nullptr);
    ~RememberPasswordDialog();

private slots:
    void onSendCodeClicked();
    void onErrorButtonClicked();

private:
    Ui::RememberPasswordDialog * ui;
    bool validUsername();
    bool validEmail();
};

#endif // REMEMBERPASSWORDDIALOG_H
