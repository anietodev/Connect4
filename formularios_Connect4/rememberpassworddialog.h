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

private:
    Ui::RememberPasswordDialog *ui;
};

#endif // REMEMBERPASSWORDDIALOG_H
