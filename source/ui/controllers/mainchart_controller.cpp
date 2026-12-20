// SPDX-FileCopyrightText: 2026 Dmitriy Alexandrov <d.alexandrov@dalogik.com>
// SPDX-License-Identifier: GPL-3.0-only

#include "mainchart_controller.hpp"

#include "commontypes.hpp"
#include "dataprocessor.hpp"
#include "udata_time.hpp"

#include <QList>
#include <QObject>
#include <QValueAxis>
#include <QXYSeries>
#include <Qt>
#include <QtContainerFwd>
#include <algorithm>
#include <cmath>
#include <set>
#include <utility>
#include <variant>

MainChartController::MainChartController(QObject *parent)
    : QObject{ parent }
{
    m_render_timer.setTimerType(Qt::PreciseTimer);

    connect(&m_render_timer, &QTimer::timeout, this, &MainChartController::render_timer_trigger);
}

void MainChartController::registerXAxis(QValueAxis *x_axis)
{
    if (!x_axis) {
        return;
    }

    m_axis_x = x_axis;
}

void MainChartController::registerSeries(int id, QXYSeries *series)
{
    if (id < 0) {
        return;
    }

    if (id >= static_cast<int>(m_series.size())) {
        m_series.resize(id + 1, nullptr);
    }

    m_series[id] = series;
}

QVariantMap MainChartController::getMeta(int channel_id, int point_index)
{
    if (channel_id < 0 || channel_id >= static_cast<int>(m_series.size()) || point_index < 0) {
        return { };
    }

    auto id = static_cast<ChannelId>(channel_id);

    auto it = m_point_meta.find(id);

    if (it == m_point_meta.end() || point_index >= it->second.size()) {
        return { };
    }

    const auto &meta = it->second[point_index];

    QVariantMap result = { { "count", meta.samples_count } };

    if (meta.samples_count == 1) {
        result["value"] = std::visit([](auto &&arg) { return QVariant(arg); }, meta.min_val);
    } else {
        result["min_value"] = std::visit([](auto &&arg) { return QVariant(arg); }, meta.min_val);
        result["max_value"] = std::visit([](auto &&arg) { return QVariant(arg); }, meta.max_val);
    }

    return result;
}

void MainChartController::set_horizontal_div(UData::Time::Duration div)
{
    if (div > UData::Time::Duration::zero()) {
        m_div_horizontal = div;
    }
}

void MainChartController::set_time_frame(UData::Time start_time, UData::Time end_time)
{
    if (start_time >= end_time) {
        clear_all_series();
        return;
    }

    if (!m_continuous_mode) {
        emit request_stored_data(start_time, end_time, m_graph_width);
    }
}

void MainChartController::receive_stored_data(const QList<GraphData> &new_data,
                                              UData::Time requested_start_time,
                                              UData::Time requested_end_time)
{
    if (m_axis_x == nullptr) {
        return;
    }

    m_axis_x->setRange(0.0, UData::to_double(requested_end_time - requested_start_time));

    m_graph_min_time = requested_start_time;
    m_graph_max_time = requested_end_time;

    std::set<ChannelId> channels_with_data{ };

    for (auto &channel_data : new_data) {
        ChannelId channel_id = channel_data.get_id();

        if (channel_id >= m_series.size()) {
            continue;
        }

        if (auto series = m_series[channel_id]) {
            series->replace(channel_data.get_values());

            m_point_meta[channel_id] = channel_data.get_meta();

            channels_with_data.insert(channel_id);
        }

        // This set will be used as a set of 'leftovers', which must be cleared
        m_channels_with_data.erase(channel_id);
    }

    for (const auto channel_id : m_channels_with_data) {
        if (auto series = m_series[channel_id]) {
            series->clear();

            m_point_meta.erase(channel_id);
        }
    }

    std::swap(m_channels_with_data, channels_with_data);
}

void MainChartController::set_chart_width(qreal width)
{
    m_graph_width = std::max(minimum_graph_width, static_cast<int>(width));
}

void MainChartController::switch_continuous_mode(bool on)
{
    if (m_continuous_mode == on) {
        return;
    }

    if (on) {
        m_render_timer.start(default_frame_period);
    } else {
        m_render_timer.stop();
    }

    m_continuous_mode = on;
}

void MainChartController::force_graph_refresh()
{
    if (m_continuous_mode) {
        return;
    }

    emit request_stored_data(m_graph_min_time, m_graph_max_time, m_graph_width);
}

void MainChartController::render_timer_trigger()
{
    if (m_continuous_mode) {
        const UData::Time end_time = UData::Time::now();
        const UData::Time::Duration time_width = m_div_horizontal * m_axis_div_count;
        const UData::Time::Duration max_drift = default_frame_period;

        emit request_recent_stored_data(end_time, time_width, max_drift, m_graph_width);
    }
}

void MainChartController::clear_all_series()
{
    for (auto &series : m_series) {
        series->clear();
    }

    m_point_meta.clear();

    m_channels_with_data.clear();
}
