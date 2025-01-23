/*** CODIGO OBTENIDO USANDO CHATGPT ***/

#ifndef UTILS_H
#define UTILS_H

#include <QLabel>
#include <QPixmap>
#include <QImage>
#include <QLineEdit>
#include <QAction>
#include <QIcon>

class Utils {
public:
    static void setCircularImage(QLabel * label, const QString & imagePath, int size);
    static void setImage(QLabel * label, const QString & imagePath, int size);
    static void addIconToLineEdit(QLineEdit * lineEdit, const QString & iconPath);
    static void showLabelWithText(QLabel * label, const QString & text, bool centerText = false);
    static void hideLabel(QLabel * label);
    static void showEmailMessageBox(const QString & emailMessage);
};

#endif // UTILS_H
