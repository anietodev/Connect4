/*** CODIGO OBTENIDO USANDO CHATGPT ***/

#include "utils.h"
#include <QPainter>
#include <QMessageBox>

void Utils::setCircularImage(QLabel * label, const QString & imagePath, int size)
{
    QImage image;
    // Carga la imagen
    if (!image.load(imagePath))
    {
        // Manejar el caso en que la imagen no se encuentre
        label->setText("Error: Imagen no encontrada");
        label->setAlignment(Qt::AlignCenter);
        return;
    }

    // Escalar la imagen al tamaño deseado
    QImage scaledImage = image.scaled(size, size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

    // Crear un QPixmap con fondo transparente
    QPixmap circularPixmap(size, size);
    circularPixmap.fill(Qt::transparent);

    QPainter painter(&circularPixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    // Dibujar un círculo con la imagen como relleno
    QBrush brush(QPixmap::fromImage(scaledImage));
    painter.setBrush(brush);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(0, 0, size, size);

    // Asignar el pixmap resultante al QLabel
    label->setPixmap(circularPixmap);

    // Configurar el QLabel para ser un círculo si no lo está
    label->setFixedSize(size, size);
    //label->setStyleSheet(QString("border-radius: %1px;").arg(size / 2));
    label->setAlignment(Qt::AlignCenter);
}

void Utils::setImage(QLabel * label, const QString & imagePath, int size)
{
    // Cargar la imagen desde el archivo
    QPixmap pixmap(imagePath);

    if (!pixmap.isNull())
    {
        // Escalar la imagen al tamaño deseado manteniendo la relación de aspecto
        QPixmap scaledPixmap = pixmap.scaled(size, size, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        // Asignar el pixmap escalado al QLabel
        label->setPixmap(scaledPixmap);

        // Ajustar el tamaño del QLabel si es necesario
        label->setFixedSize(size, size);
        label->setAlignment(Qt::AlignCenter);
    }
    else
    {
        // Manejar el caso en que la imagen no se encuentre
        label->setText("Error: Imagen no encontrada");
        label->setAlignment(Qt::AlignCenter);
    }
}

// Funcion para agregar un icono a un QLineEdit
void Utils::addIconToLineEdit(QLineEdit * lineEdit, const QString & iconPath)
{
    // Verificar si ya existe una acción en la posición de la derecha (TrailingPosition)
    QList<QAction*> actions = lineEdit->actions();

    QAction *iconAction = nullptr;
    for (QAction *action : actions)
    {
        // Verificar si la acción está asociada al QLineEdit (su parentWidget)
        if (action->parent() == lineEdit)
        {
            iconAction = action;  // Encontrar la acción existente asociada
            break;
        }
    }

    // Si no se encontró una acción, crear una nueva
    if (!iconAction)
    {
        iconAction = new QAction(lineEdit);
        lineEdit->addAction(iconAction, QLineEdit::TrailingPosition);
    }

    // Establecer el nuevo icono (puede ser un icono de tick o cross)
    iconAction->setIcon(QIcon(iconPath));  // Establecer el nuevo icono
}

// Funcion para mostrar una etiqueta con texto
void Utils::showLabelWithText(QLabel * label, const QString & text, bool centerText)
{
    if (!label)
    {
        return;  // Asegurarse de que la etiqueta no sea nula
    }

    // Asignar el texto al QLabel
    label->setText(text);

    // Centrar el texto si se indica
    if (centerText)
    {
        label->setAlignment(Qt::AlignCenter);
    }

    // Hacer visible el QLabel
    label->setVisible(true);
}

void Utils::hideLabel(QLabel * label)
{
    if (!label)
    {
        return;  // Asegurarse de que la etiqueta no sea nula
    }

    // Ocultar el QLabel
    label->setVisible(false);
}

void Utils::showEmailMessageBox(const QString & emailMessage) {
    QMessageBox messageBox;
    messageBox.setIcon(QMessageBox::Information);
    messageBox.setWindowTitle("Mensaje de Correo");
    messageBox.setText("Código de Verificación: " + emailMessage); // Contenido del mensaje
    messageBox.setStandardButtons(QMessageBox::Ok); // Boton "OK"
    messageBox.setDefaultButton(QMessageBox::Ok);

    // Anyadir icono de email
    QPixmap icon(":/images/icons/email.png"); // Ruta al icono
    QPixmap scaledIcon = icon.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation); // Escalado a 64x64 px
    messageBox.setIconPixmap(scaledIcon); // Establecer el icono escalado

    messageBox.exec(); // Muestra la ventana
}
