#ifndef MODIFYUSERDIALOG_H
#define MODIFYUSERDIALOG_H

#include <QDialog>

namespace Ui {
class ModifyUserDialog;
}

class ModifyUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ModifyUserDialog(QWidget *parent = nullptr);
    ~ModifyUserDialog();

private:
    Ui::ModifyUserDialog *ui;
};

#endif // MODIFYUSERDIALOG_H
