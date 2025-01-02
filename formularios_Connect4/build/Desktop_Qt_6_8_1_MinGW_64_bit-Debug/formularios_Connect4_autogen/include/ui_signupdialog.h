/********************************************************************************
** Form generated from reading UI file 'signupdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SIGNUPDIALOG_H
#define UI_SIGNUPDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QToolButton>

QT_BEGIN_NAMESPACE

class Ui_SignupDialog
{
public:
    QGridLayout *gridLayout;
    QLabel *label;
    QLabel *loginLabel;
    QSpacerItem *horizontalSpacer_9;
    QHBoxLayout *horizontalLayout_3;
    QLabel *signupLabel;
    QPushButton *pushButton;
    QSpacerItem *horizontalSpacer_8;
    QSpacerItem *verticalSpacer_2;
    QSpacerItem *verticalSpacer_7;
    QLabel *usernameLabel;
    QLineEdit *passwordLineEdit;
    QSpacerItem *verticalSpacer_5;
    QLineEdit *lineEdit;
    QHBoxLayout *horizontalLayout_6;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *loginButton;
    QSpacerItem *horizontalSpacer_6;
    QLabel *label_2;
    QToolButton *passwordToolButton;
    QLabel *passwordLabel;
    QToolButton *usernameToolButton;
    QSpacerItem *verticalSpacer_6;
    QLabel *emailLabel;
    QDateEdit *dateEdit;
    QSpacerItem *verticalSpacer_8;
    QLineEdit *usernameLineEdit;
    QLineEdit *emailLineEdit;
    QSpacerItem *verticalSpacer_4;
    QSpacerItem *verticalSpacer_3;
    QSpacerItem *verticalSpacer;

    void setupUi(QDialog *SignupDialog)
    {
        if (SignupDialog->objectName().isEmpty())
            SignupDialog->setObjectName("SignupDialog");
        SignupDialog->resize(435, 491);
        gridLayout = new QGridLayout(SignupDialog);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(SignupDialog);
        label->setObjectName("label");

        gridLayout->addWidget(label, 12, 1, 1, 1);

        loginLabel = new QLabel(SignupDialog);
        loginLabel->setObjectName("loginLabel");
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        loginLabel->setFont(font);
        loginLabel->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        loginLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(loginLabel, 1, 1, 1, 1);

        horizontalSpacer_9 = new QSpacerItem(111, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(horizontalSpacer_9, 20, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        signupLabel = new QLabel(SignupDialog);
        signupLabel->setObjectName("signupLabel");
        QFont font1;
        font1.setPointSize(9);
        font1.setUnderline(false);
        signupLabel->setFont(font1);

        horizontalLayout_3->addWidget(signupLabel);

        pushButton = new QPushButton(SignupDialog);
        pushButton->setObjectName("pushButton");
        QFont font2;
        font2.setPointSize(9);
        font2.setUnderline(true);
        pushButton->setFont(font2);
        pushButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_3->addWidget(pushButton);


        gridLayout->addLayout(horizontalLayout_3, 21, 1, 1, 1);

        horizontalSpacer_8 = new QSpacerItem(110, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(horizontalSpacer_8, 21, 2, 1, 1);

        verticalSpacer_2 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout->addItem(verticalSpacer_2, 19, 1, 1, 1);

        verticalSpacer_7 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout->addItem(verticalSpacer_7, 8, 1, 1, 1);

        usernameLabel = new QLabel(SignupDialog);
        usernameLabel->setObjectName("usernameLabel");

        gridLayout->addWidget(usernameLabel, 3, 1, 1, 1);

        passwordLineEdit = new QLineEdit(SignupDialog);
        passwordLineEdit->setObjectName("passwordLineEdit");

        gridLayout->addWidget(passwordLineEdit, 10, 1, 1, 1);

        verticalSpacer_5 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout->addItem(verticalSpacer_5, 5, 1, 1, 1);

        lineEdit = new QLineEdit(SignupDialog);
        lineEdit->setObjectName("lineEdit");

        gridLayout->addWidget(lineEdit, 13, 1, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        horizontalSpacer_5 = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_5);

        loginButton = new QPushButton(SignupDialog);
        loginButton->setObjectName("loginButton");
        loginButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_6->addWidget(loginButton);

        horizontalSpacer_6 = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_6);


        gridLayout->addLayout(horizontalLayout_6, 20, 1, 1, 1);

        label_2 = new QLabel(SignupDialog);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 16, 1, 1, 1);

        passwordToolButton = new QToolButton(SignupDialog);
        passwordToolButton->setObjectName("passwordToolButton");

        gridLayout->addWidget(passwordToolButton, 10, 2, 1, 1);

        passwordLabel = new QLabel(SignupDialog);
        passwordLabel->setObjectName("passwordLabel");

        gridLayout->addWidget(passwordLabel, 9, 1, 1, 1);

        usernameToolButton = new QToolButton(SignupDialog);
        usernameToolButton->setObjectName("usernameToolButton");

        gridLayout->addWidget(usernameToolButton, 4, 2, 1, 1);

        verticalSpacer_6 = new QSpacerItem(20, 1, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout->addItem(verticalSpacer_6, 0, 1, 1, 1);

        emailLabel = new QLabel(SignupDialog);
        emailLabel->setObjectName("emailLabel");

        gridLayout->addWidget(emailLabel, 6, 1, 1, 1);

        dateEdit = new QDateEdit(SignupDialog);
        dateEdit->setObjectName("dateEdit");

        gridLayout->addWidget(dateEdit, 18, 1, 1, 1);

        verticalSpacer_8 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout->addItem(verticalSpacer_8, 11, 1, 1, 1);

        usernameLineEdit = new QLineEdit(SignupDialog);
        usernameLineEdit->setObjectName("usernameLineEdit");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(usernameLineEdit->sizePolicy().hasHeightForWidth());
        usernameLineEdit->setSizePolicy(sizePolicy);
        usernameLineEdit->setMinimumSize(QSize(0, 0));

        gridLayout->addWidget(usernameLineEdit, 4, 1, 1, 1);

        emailLineEdit = new QLineEdit(SignupDialog);
        emailLineEdit->setObjectName("emailLineEdit");

        gridLayout->addWidget(emailLineEdit, 7, 1, 1, 1);

        verticalSpacer_4 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout->addItem(verticalSpacer_4, 2, 1, 1, 1);

        verticalSpacer_3 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout->addItem(verticalSpacer_3, 15, 1, 1, 1);

        verticalSpacer = new QSpacerItem(20, 1, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout->addItem(verticalSpacer, 22, 1, 1, 1);


        retranslateUi(SignupDialog);

        QMetaObject::connectSlotsByName(SignupDialog);
    } // setupUi

    void retranslateUi(QDialog *SignupDialog)
    {
        SignupDialog->setWindowTitle(QCoreApplication::translate("SignupDialog", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("SignupDialog", "Confirmar Contrase\303\261a", nullptr));
        loginLabel->setText(QCoreApplication::translate("SignupDialog", "Registrarse", nullptr));
        signupLabel->setText(QCoreApplication::translate("SignupDialog", "\302\277Ya tienes una cuenta?", nullptr));
        pushButton->setText(QCoreApplication::translate("SignupDialog", "Iniciar Sesi\303\263n", nullptr));
        usernameLabel->setText(QCoreApplication::translate("SignupDialog", "Usuario", nullptr));
        loginButton->setText(QCoreApplication::translate("SignupDialog", "Registrarse", nullptr));
        label_2->setText(QCoreApplication::translate("SignupDialog", "Fecha de Nacimiento", nullptr));
        passwordToolButton->setText(QCoreApplication::translate("SignupDialog", "...", nullptr));
        passwordLabel->setText(QCoreApplication::translate("SignupDialog", "Contrase\303\261a", nullptr));
#if QT_CONFIG(tooltip)
        usernameToolButton->setToolTip(QCoreApplication::translate("SignupDialog", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        usernameToolButton->setText(QCoreApplication::translate("SignupDialog", "...", nullptr));
        emailLabel->setText(QCoreApplication::translate("SignupDialog", "Correo", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SignupDialog: public Ui_SignupDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SIGNUPDIALOG_H
