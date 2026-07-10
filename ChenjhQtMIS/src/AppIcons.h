#ifndef APPICONS_H
#define APPICONS_H

#include <QIcon>
#include <QColor>
#include <QString>

class QAbstractButton;

class AppIcons
{
public:
    static QIcon get(const QString &name, const QColor &color = QColor(QStringLiteral("#4f5969")));
    static void apply(QAbstractButton *button,
                      const QString &name,
                      const QString &toolTip = QString(),
                      const QColor &color = QColor(QStringLiteral("#4f5969")));
};

#endif
