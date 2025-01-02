#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

    bool isAuthenticated() const;

private slots:
    void onLoginClicked();

private:
    Ui::LoginDialog * ui;
    bool authenticated = false;
};

#endif // LOGINDIALOG_H
