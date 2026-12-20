// SPDX-FileCopyrightText: 2026 Dmitriy Alexandrov <d.alexandrov@dalogik.com>
// SPDX-License-Identifier: GPL-3.0-only

#include "appcontroller_singleton.hpp"

#include "appcontroller.hpp"

#include <QJSEngine>
#include <QQmlEngine>

void AppControllerForeign::set_controller_instance(AppController *instance)
{
    m_instance = instance;
}

void AppControllerForeign::clear_controller_instance()
{
    if (m_instance) {
        m_instance = nullptr;
    }
}

AppController *AppControllerForeign::create([[maybe_unused]] QQmlEngine *engine,
                                            [[maybe_unused]] QJSEngine *js_engine)
{
    if (m_instance) {
        QJSEngine::setObjectOwnership(m_instance, QJSEngine::CppOwnership);
    }

    return m_instance;
}
