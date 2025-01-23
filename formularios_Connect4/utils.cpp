/*
 * Autor: Andrea
 * Fecha: 23/01/2025
 * Descripción: Este archivo contiene la implementación de utilidades auxiliares para la interfaz de usuario,
 * como configuración de imágenes circulares, manejo de QLabel, QLineEdit y ventanas emergentes (QMessageBox).
 */

/*** CODIGO OBTENIDO USANDO CHATGPT ***/

#include "utils.h"
#include <QPainter>
#include <QMessageBox>

/**
 * @brief Configura una QLabel con una imagen circular.
 * @param label QLabel donde se mostrará la imagen circular.
 * @param imagePath Ruta de la imagen a cargar.
 * @param size Tamaño del círculo (ancho y alto de la QLabel).
 */
void Utils::setCircularImage(QLabel *label, const QString &imagePath, int size)
{
    QImage image;

    // Cargar la imagen desde la ruta proporcionada.
    if (!image.load(imagePath))
    {
        // Manejo de error: mostrar mensaje si la imagen no se encuentra.
        label->setText("Error: Imagen no encontrada");
        label->setAlignment(Qt::AlignCenter);
        return;
    }

    // Escalar la imagen al tamaño deseado manteniendo la proporción.
    QImage scaledImage = image.scaled(size, size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

    // Crear un QPixmap transparente para dibujar el círculo.
    QPixmap circularPixmap(size, size);
    circularPixmap.fill(Qt::transparent);

    // Dibujar la imagen en forma de círculo.
    QPainter painter(&circularPixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QPixmap::fromImage(scaledImage)));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(0, 0, size, size);

    // Configurar el QLabel con la imagen circular.
    label->setPixmap(circularPixmap);
    label->setFixedSize(size, size);
    label->setAlignment(Qt::AlignCenter);
}

/**
 * @brief Configura una QLabel con una imagen escalada.
 * @param label QLabel donde se mostrará la imagen.
 * @param imagePath Ruta de la imagen a cargar.
 * @param size Tamaño máximo de la QLabel (ancho y alto).
 */
void Utils::setImage(QLabel *label, const QString &imagePath, int size)
{
    QPixmap pixmap(imagePath);

    if (!pixmap.isNull())
    {
        // Escalar la imagen al tamaño deseado manteniendo la relación de aspecto.
        QPixmap scaledPixmap = pixmap.scaled(size, size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        label->setPixmap(scaledPixmap);
        label->setFixedSize(size, size);
        label->setAlignment(Qt::AlignCenter);
    }
    else
    {
        // Manejo de error: mostrar mensaje si la imagen no se encuentra.
        label->setText("Error: Imagen no encontrada");
        label->setAlignment(Qt::AlignCenter);
    }
}

/**
 * @brief Agrega un ícono a un QLineEdit.
 * @param lineEdit QLineEdit al que se añadirá el ícono.
 * @param iconPath Ruta del ícono a agregar.
 */
void Utils::addIconToLineEdit(QLineEdit *lineEdit, const QString &iconPath)
{
    // Verificar si ya existe una acción asociada al QLineEdit.
    QAction *iconAction = nullptr;
    for (QAction *action : lineEdit->actions())
    {
        if (action->parent() == lineEdit)
        {
            iconAction = action;
            break;
        }
    }

    // Crear una nueva acción si no existe.
    if (!iconAction)
    {
        iconAction = new QAction(lineEdit);
        lineEdit->addAction(iconAction, QLineEdit::TrailingPosition);
    }

    // Asignar el ícono a la acción.
    iconAction->setIcon(QIcon(iconPath));
}

/**
 * @brief Muestra un QLabel con texto opcionalmente centrado.
 * @param label QLabel donde se mostrará el texto.
 * @param text Texto a mostrar en el QLabel.
 * @param centerText Indica si el texto debe estar centrado.
 */
void Utils::showLabelWithText(QLabel *label, const QString &text, bool centerText)
{
    if (!label)
        return; // Verificar que el QLabel no sea nulo.

    label->setText(text);

    if (centerText)
    {
        label->setAlignment(Qt::AlignCenter);
    }

    label->setVisible(true);
}

/**
 * @brief Oculta un QLabel.
 * @param label QLabel a ocultar.
 */
void Utils::hideLabel(QLabel *label)
{
    if (!label)
        return; // Verificar que el QLabel no sea nulo.

    label->setVisible(false);
}

/**
 * @brief Muestra una ventana emergente (QMessageBox) con un mensaje de correo electrónico.
 * @param emailMessage Mensaje que se mostrará en la ventana emergente.
 */
void Utils::showEmailMessageBox(const QString &emailMessage)
{
    QMessageBox messageBox;
    messageBox.setIcon(QMessageBox::Information);
    messageBox.setWindowTitle("Mensaje de Correo");
    messageBox.setText("Código de Verificación: " + emailMessage);

    // Agregar botón "OK".
    messageBox.setStandardButtons(QMessageBox::Ok);
    messageBox.setDefaultButton(QMessageBox::Ok);

    // Agregar un ícono al mensaje.
    QPixmap icon(":/images/icons/email.png");
    QPixmap scaledIcon = icon.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    messageBox.setIconPixmap(scaledIcon);

    messageBox.exec();
}
