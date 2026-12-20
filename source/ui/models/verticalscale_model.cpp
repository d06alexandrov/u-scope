// SPDX-FileCopyrightText: 2026 Dmitriy Alexandrov <d.alexandrov@dalogik.com>
// SPDX-License-Identifier: GPL-3.0-only

#include "verticalscale_model.hpp"

#include "commontypes.hpp"
#include "input_conversion.hpp"

#include <QObject>
#include <QString>
#include <cstddef>
#include <cstdint>
#include <ratio>
#include <vector>

VerticalScaleModel::VerticalScaleModel(size_t channelCount, QObject *parent)
    : QObject{ parent }
    , m_channel_scales_uval(std::vector<int64_t>(channelCount, default_division_uval))
    , m_channel_offset(std::vector<double>(channelCount))
{
}

int VerticalScaleModel::vGridCells() const
{
    return default_grid_cells;
}

int VerticalScaleModel::qDialValue(int channel_id) const
{
    if (channel_id < 0 || channel_id >= static_cast<int>(m_channel_scales_uval.size())) {
        return InputConversion::div_uval_to_qdial_value(default_division_uval);
    }

    return InputConversion::div_uval_to_qdial_value(m_channel_scales_uval.at(channel_id));
}

qreal VerticalScaleModel::vScaleFactor(ChannelId id) const
{
    if (id >= m_channel_scales_uval.size()) {
        return std::micro::den / (std::micro::num * static_cast<qreal>(default_division_uval));
    }

    return std::micro::den / (std::micro::num * static_cast<qreal>(m_channel_scales_uval.at(id)));
}

QString VerticalScaleModel::vScaleText(ChannelId id) const
{
    if (id >= m_channel_scales_uval.size()) {
        return InputConversion::unit_scale_to_string(default_division_uval);
    }

    return InputConversion::unit_scale_to_string(m_channel_scales_uval.at(id));
}

void VerticalScaleModel::qDialValueUpdate(int channel_id, int dial_value)
{
    if (channel_id < 0 || channel_id >= static_cast<int>(m_channel_scales_uval.size())) {
        return;
    }

    m_channel_scales_uval.at(channel_id) = InputConversion::qdial_value_to_div_uval(dial_value);

    emit vDivisionChanged();
}

void VerticalScaleModel::vOffsetMove(int channel_id, qreal offset_shift)
{
    if (channel_id < 0 || channel_id >= static_cast<int>(m_channel_offset.size())) {
        return;
    }

    m_channel_offset[channel_id] += offset_shift;

    emit vOffsetChanged();
}

qreal VerticalScaleModel::vOffset(ChannelId id) const
{
    if (id >= m_channel_offset.size()) {
        return 0.0;
    }

    return m_channel_offset[id];
}

void VerticalScaleModel::reset_channel(ChannelId id)
{
    if (id < m_channel_scales_uval.size()) {
        m_channel_scales_uval[id] = default_division_uval;

        emit vDivisionChanged();
    }

    if (id < m_channel_offset.size()) {
        m_channel_offset[id] = 0.0;

        emit vOffsetChanged();
    }
}
