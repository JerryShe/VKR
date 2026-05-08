#pragma once

#include <QModbusPdu>
#include <QModbusResponse>
#include <QModbusTcpServer>
#include <functional>

#include "EmuPduHandler.h"
#include "EmuState.h"

class EmuModbusTcpServer : public QModbusTcpServer {
public:
    explicit EmuModbusTcpServer(EmuState *state, QObject *parent = nullptr)
        : QModbusTcpServer(parent), state_(state) {}
    std::function<void(QModbusPdu::FunctionCode)> onRequestProcessed;

protected:
    QModbusResponse processRequest(const QModbusPdu &request) override {
        const auto fc = request.functionCode();
        if (state_) {
            if (auto r = emuTryHandleSpecialPdu(this, request, state_)) {
                if (onRequestProcessed) {
                    onRequestProcessed(fc);
                }
                return *r;
            }
            if (fc == QModbusPdu::ReadFifoQueue) {
                state_->touchCommEvent(0x18);
            } else if (fc == QModbusPdu::MaskWriteRegister) {
                state_->touchCommEvent(0x16);
            } else if (fc == QModbusPdu::EncapsulatedInterfaceTransport) {
                state_->touchCommEvent(0x2B);
                emuPushDeviceIdentificationFromState(this, state_);
            }
        }
        QModbusResponse resp = QModbusTcpServer::processRequest(request);
        if (onRequestProcessed) {
            onRequestProcessed(fc);
        }
        return resp;
    }

private:
    EmuState *state_ = nullptr;
};
