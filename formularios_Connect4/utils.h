/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo define la clase Utils, que proporciona funciones utilitarias
 * para manejar imágenes, etiquetas, campos de entrada y cuadros de mensajes en una aplicación
 * basada en Qt. Estas funciones facilitan tareas comunes relacionadas con la interfaz gráfica
 * del usuario, como la manipulación de imágenes o la configuración de estilos.
 */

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
