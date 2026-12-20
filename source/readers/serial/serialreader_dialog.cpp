// SPDX-FileCopyrightText: 2026 Dmitriy Alexandrov <d.alexandrov@dalogik.com>
// SPDX-License-Identifier: GPL-3.0-only

#include "serialreader_dialog.hpp"

#include "serialreader.hpp"
#include "universalreader.hpp"

#include <QSerialPortInfo>
#include <memory>

std::shared_ptr<UniversalReaderConfig> SerialReaderDialogConfig::to_reader_config() const
{
    auto config = std::make_shared<SerialReaderConfig>();

    config->port_name = port_name;
    config->baud_rate = baud_rate;
    config->data_bits = data_bits;
    config->parity = parity;
    config->stop_bits = stop_bits;
    config->flow_control = flow_control;

    config->format = format;
    config->field_configs = field_configs;

    return config;
}
