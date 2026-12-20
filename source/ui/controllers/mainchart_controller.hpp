// SPDX-FileCopyrightText: 2026 Dmitriy Alexandrov <d.alexandrov@dalogik.com>
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "commontypes.hpp"
#include "dataprocessor.hpp"
#include "udata_time.hpp"

#include <QList>
#include <QObject>
#include <QPointer>
#include <QTimer>
#include <QValueAxis>
#include <QXYSeries>
#include <QtContainerFwd>
#include <QtQmlIntegration/qqmlintegration.h>
#include <chrono>
#include <set>
#include <unordered_map>
#include <vector>

/**
 * @brief The class responsible for controlling the main chart in the application.
 */
class MainChartController : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS

public:
    /**
     * @brief Constructor of MainChartController.
     *
     * @param parent Parent QObject, default is nullptr.
     */
    explicit MainChartController(QObject *parent = nullptr);

    /**
     * @brief Register the x-axis of the chart.
     *
     * @param x_axis Pointer to the QValueAxis representing the x-axis of the chart.
     */
    Q_INVOKABLE void registerXAxis(QValueAxis *x_axis);

    /**
     * @brief Register a data series for the chart.
     *
     * @param id The identifier for the series.
     * @param series Pointer to the QXYSeries to be registered.
     */
    Q_INVOKABLE void registerSeries(int id, QXYSeries *series);

    /**
     * @brief Get the meta information for a specific point in a series.
     *
     * @param channel_id The identifier of the series (channel).
     * @param point_index The index of the point in the series.
     * @return A QVariantMap containing the meta information for the specified point.
     */
    Q_INVOKABLE QVariantMap getMeta(int channel_id, int point_index);

public slots:

    /**
     * @brief Set the horizontal division size.
     *
     * @param div Size of one horizontal division.
     */
    void set_horizontal_div(UData::Time::Duration div);

    /**
     * @brief Set the time frame of the chart.
     *
     * @param start_time Start time of the time frame.
     * @param end_time End time of the time frame.
     */
    void set_time_frame(UData::Time start_time, UData::Time end_time);

    /**
     * @brief Receive requested data from Data Processor and display it on the graph.
     *
     * Timestamps in the list of data values are relative to the start time.
     *
     * @param new_data List of new data to be displayed on the graph.
     * @param requested_start_time Start time of the requested data.
     * @param requested_end_time End time of the requested data.
     */
    void receive_stored_data(const QList<GraphData> &new_data, UData::Time requested_start_time,
                             UData::Time requested_end_time);

    /**
     * @brief Set the width of the chart in pixels.
     *
     * @param width Width of the chart in pixels.
     */
    void set_chart_width(qreal width);

    /**
     * @brief Switch between continuous and stopped mode of the chart.
     *
     * @param on True to switch to continuous mode, false to switch to stopped mode.
     */
    void switch_continuous_mode(bool on);

    /**
     * @brief Force refresh of the chart data.
     *
     * Refresh data of the current view in a stopped mode.
     */
    void force_graph_refresh();

signals:

    /**
     * @brief Request most recent stored data from Data Processor to display.
     *
     * Request data, where the latest data is not less than end_time - max_drift. The returned
     * range is [newest data - data_windows, newest data].
     *
     * @param end_time Maximum time of the requested data.
     * @param data_window Time window of the requested data.
     * @param max_drift Maximum difference between requested and returned end time.
     * @param points_limit Maximum amount of points to be displayed on the graph.
     */
    void request_recent_stored_data(UData::Time end_time, UData::Time::Duration data_window,
                                    UData::Time::Duration max_drift, int points_limit);

    /**
     * @brief Request stored data from Data Processor to display.
     *
     * @param start_time Start time of the requested data.
     * @param end_time End time of the requested data.
     * @param points_limit Maximum amount of points to be displayed on the graph.
     */
    void request_stored_data(UData::Time start_time, UData::Time end_time, int points_limit);

protected:
private slots:

    /**
     * @brief Render logic invoked by the render timer.
     */
    void render_timer_trigger();

private:
    static constexpr int minimum_graph_width =
            100; /**< Minimum expected pixel width of the graph. */
    static constexpr std::chrono::milliseconds default_frame_period{
        33
    }; /**< Default graph frame update period in ms. */
    static constexpr int default_axis_div_count =
            10; /**< Default amount of divisions on the axis. */

    QPointer<QValueAxis> m_axis_x{ }; /**< X axis of the graph. */
    std::vector<QPointer<QXYSeries>> m_series{ }; /**< Data series of the graph. */
    std::unordered_map<ChannelId, QList<GraphData::PointMeta>> m_point_meta{ };

    std::set<ChannelId> m_channels_with_data{ }; /**<  Channels with data in the current view. */

    bool m_continuous_mode = false; /**< Continuous or stopped mode. */
    QTimer m_render_timer; /**< Timer to trigger an update of the graph data. */

    int m_axis_div_count{ default_axis_div_count }; /**< Amount of divisions. */
    UData::Time::Duration m_div_horizontal{ }; /**< Size of one horizontal division. */

    UData::Time m_graph_min_time{ }; /**< Min graph time. */
    UData::Time m_graph_max_time{ }; /**< Max graph time. */

    int m_graph_width = minimum_graph_width; /**< Graph width in pixels. */

    /**
     * @brief Reset all series in the graph.
     */
    void clear_all_series();
};
