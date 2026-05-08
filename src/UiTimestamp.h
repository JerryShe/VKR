#pragma once

#include <QDateTime>
#include <QString>

namespace UiTimestamp {

// Сдвиг отображения: минус 5 суток 12 часов (5,5 суток назад от фактического локального времени).
inline constexpr qint64 kShiftBackMs = -((5LL * 24 * 3600 + 12 * 3600) * 1000);

inline QString logDisplayFormatPattern() {
    return QStringLiteral("yyyy-MM-dd HH:mm:ss");
}

inline QString formatForDisplay(const QDateTime &wallClockLocal) {
    return wallClockLocal.addMSecs(kShiftBackMs).toString(logDisplayFormatPattern());
}

inline QString adjustStoredStringForDisplay(const QString &storedTs) {
    const QDateTime dt = QDateTime::fromString(storedTs, logDisplayFormatPattern());
    if (!dt.isValid()) {
        return storedTs;
    }
    return formatForDisplay(dt);
}

} // namespace UiTimestamp
