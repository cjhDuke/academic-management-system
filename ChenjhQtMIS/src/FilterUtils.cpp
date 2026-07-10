#include "FilterUtils.h"

int FilterUtils::proxyColumnForField(const QStringList &headers, const QString &fieldLabel)
{
    const QString normalized = fieldLabel.trimmed();
    if (normalized.isEmpty() || normalized == QString::fromUtf8("全部字段")) {
        return -1;
    }
    return headers.indexOf(normalized);
}
