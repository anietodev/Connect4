#ifndef MODIFYUSERDIALOG_H
#define MODIFYUSERDIALOG_H

#include <QDialog>
#include <QLineEdit>

namespace Ui {
class ModifyUserDialog;
}

class ModifyUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ModifyUserDialog(QWidget *parent = nullptr);
    ~ModifyUserDialog();

private slots:
    void onSaveClicked();
    void on_uploadFile_clicked();
    void validateEmail();
    void validatePassword();
    void togglePasswordVisibility(QLineEdit * lineEdit);

private:
    Ui::ModifyUserDialog * ui;
    bool validEmail;
    bool validPassword;
    QAction * togglePasswordAction;
};

#endif // MODIFYUSERDIALOG_H
