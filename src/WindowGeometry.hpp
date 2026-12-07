#pragma once

#include <optional>

#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/render/OpenGL.hpp>

namespace LiquidGlass::WindowGeometry {

[[nodiscard]] inline std::optional<CBox> computeWindowBox(PHLWINDOW window, PHLMONITOR monitor) {
    if (!window || !monitor)
        return std::nullopt;

    const auto workspace = window->m_workspace;
    const bool isPinned = (window->m_state & Desktop::View::WINDOW_STATE_PINNED) != Desktop::View::WINDOW_STATE_NONE;
    const auto workspaceOffset = workspace && !isPinned ? workspace->m_renderOffset->value() : Vector2D();

    auto box = window->getWindowMainSurfaceBox();
    box.translate(workspaceOffset);
    box.translate(-monitor->m_position + window->presentation().floatingOffset());
    box.scale(monitor->m_scale);
    box.round();
    return box;
}

} // namespace LiquidGlass::WindowGeometry
