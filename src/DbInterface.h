#pragma once
#include <QSqlDatabase>
#include <QString>
#include "LogEntry.h"

class QSqlTableModel;

class DbInterface {
public:
    enum LogColumn {
        Id = 0,
        Timestamp = 1,
        Direction = 2,
        RawHex = 3,
        Decoded = 4
    };

    static constexpr const char *kTsField = "ts";
    static constexpr const char *kDirectionField = "direction";
    static constexpr const char *kRawHexField = "raw_hex";
    static constexpr const char *kDecodedField = "decoded";

    DbInterface(); ~DbInterface();
    bool init(const QString &dbPath);
    bool insert(const LogEntry &message);
    QSqlTableModel *logModel() const;
    bool exportToCsv(const QString &filePath) const;
    bool clearAll();
    QSqlTableModel *commandTemplatesModel() const;
    bool isReady() const { return db_.isOpen() && logModel_ != nullptr && commandTemplatesModel_ != nullptr; }

private:
    QSqlDatabase db_;
    QSqlTableModel *logModel_ = nullptr;
    QSqlTableModel *commandTemplatesModel_ = nullptr;
};
