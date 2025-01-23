#ifndef REMEMBERPASSWORDENDDIALOG_H
#define REMEMBERPASSWORDENDDIALOG_H

#include <QDialog>

namespace Ui {
class RememberPasswordEndDialog;
}

class RememberPasswordEndDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RememberPasswordEndDialog(QWidget *parent = nullptr);
    ~RememberPasswordEndDialog();

private slots:
    void onLoginClicked();

private:
    Ui::RememberPasswordEndDialog *ui;
};

#endif // REMEMBERPASSWORDENDDIALOG_H
