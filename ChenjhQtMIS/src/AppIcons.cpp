#include "AppIcons.h"

#include <QAbstractButton>
#include <QPainter>
#include <QPixmap>
#include <QSize>

QIcon AppIcons::get(const QString &name, const QColor &color)
{
    const QIcon source(QStringLiteral(":/icons/icons/%1.svg").arg(name));
    QPixmap pixmap = source.pixmap(QSize(24, 24));
    QPainter painter(&pixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(pixmap.rect(), color);
    painter.end();
    return QIcon(pixmap);
}

void AppIcons::apply(QAbstractButton *button, const QString &name, const QString &toolTip, const QColor &color)
{
    button->setIcon(get(name, color));
    button->setIconSize(QSize(18, 18));
    if (!toolTip.isEmpty()) {
        button->setToolTip(toolTip);
    }
}
