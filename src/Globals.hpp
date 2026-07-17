#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <hyprland/src/desktop/DesktopTypes.hpp>
#include <hyprland/src/helpers/signal/Signal.hpp>
#include <hyprland/src/render/Framebuffer.hpp>
#include <hyprland/src/plugins/HookSystem.hpp>
#include <hyprutils/math/Box.hpp>

#include "ShaderManager.hpp"

class CGlassDecoration;

namespace LiquidGlass {

struct SLayerGlassState {
    PHLLSREF layer;
    SP<Render::IFramebuffer> sampleFramebuffer;
    SP<Render::IFramebuffer> blurTempFramebuffer;
    Vector2D samplePaddingRatio;
};

struct SGlobalState {
    CShaderManager shaderManager;
    std::vector<WP<CGlassDecoration>> decorations;
    std::vector<UP<SLayerGlassState>> layerStates;
    std::vector<std::string> excludedClasses;
    std::vector<std::string> layerNamespaces;
    std::unordered_map<uintptr_t, std::vector<CBox>> lastGlassBoxes;
    std::vector<CHyprSignalListener> listeners;
    CFunctionHook* renderPassHook = nullptr;
    CFunctionHook* renderWindowHook = nullptr;
    CFunctionHook* renderLayerHook = nullptr;
    CFunctionHook* windowOpaqueHook = nullptr;
};

inline UP<SGlobalState> g_state;

void notifyError(std::string_view message);

} // namespace LiquidGlass
