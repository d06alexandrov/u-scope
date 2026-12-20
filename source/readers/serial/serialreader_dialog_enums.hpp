// SPDX-FileCopyrightText: 2026 Dmitriy Alexandrov <d.alexandrov@dalogik.com>
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <QObject>
#include <QSerialPort>
#include <QtQmlIntegration/qqmlintegration.h>

namespace SerialPort {

struct SerialPortForeign
{
    Q_GADGET
    QML_FOREIGN_NAMESPACE(QSerialPort)
    QML_NAMED_ELEMENT(SerialPort)
};

} // namespace SerialPort