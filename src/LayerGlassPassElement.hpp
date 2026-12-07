#pragma once

#include <hyprland/src/desktop/view/LayerSurface.hpp>
#include <hyprland/src/render/pass/PassElement.hpp>

#include "Globals.hpp"

class CLayerGlassPassElement : public IPassElement {
  public:
    struct SLayerGlassPassData {
        PHLLS layer;
        LiquidGlass::SLayerGlassState* state = nullptr;
        float alpha = 1.0F;
    };

    explicit CLayerGlassPassElement(const SLayerGlassPassData& data);

    std::vector<UP<IPassElement>> draw(Render::CRenderContext& ctx) override;
    bool needsLiveBlur(Render::CRenderContext& ctx) override;
    bool needsPrecomputeBlur(Render::CRenderContext& ctx) override;
    bool disableSimplification(Render::CRenderContext& ctx) override;
    bool undiscardable(Render::CRenderContext& ctx) override;
    std::optional<CBox> boundingBox(Render::CRenderContext& ctx) override;
    std::optional<CBox> effectBox(Render::CRenderContext& ctx);
    ePassElementType type() override;

    const char* passName() override {
        return "CLayerGlassPassElement";
    }

  private:
    SLayerGlassPassData m_data;
};
