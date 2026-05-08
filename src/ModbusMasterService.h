#pragma once

#include <QModbusClient>
#include <QModbusPdu>
#include <QObject>
#include <QVector>

#include "ModbusMasterClients.h"
#include "ModbusParsedCommand.h"

class DbInterface;

class ModbusMasterService : public QObject {
    Q_OBJECT
public:
    explicit ModbusMasterService(DbInterface *dbInterface, QObject *parent = nullptr);
    void setRtuConnection(const QString &portName, int baudRate, int timeoutMs, int numberOfRetries);
    void setTcpConnection(const QString &host, int port, int timeoutMs, int numberOfRetries);
    bool connectDevice();
    void disconnectDevice();

    void executeParsed(const ModbusParsedCommand &command);

    bool isTcpMode() const;

signals:
    void errorMessage(const QString &errorText);
    void replyError(const QString &errorText);

private:
    void logAduPdu(const QModbusPdu &pdu, bool isRequest);
    void logRawAdu(const QByteArray &fullFrameWithoutMbap, bool isRequest);

    MasterModbusRtuClient rtuClient_;
    MasterModbusTcpClient tcpClient_;
    QModbusClient *activeClient_ = nullptr;
    DbInterface *dbInterface_ = nullptr;
    int slaveId_ = 1;
};
