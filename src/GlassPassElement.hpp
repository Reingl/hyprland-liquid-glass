#pragma once

#include <hyprland/src/render/pass/PassElement.hpp>

class CGlassDecoration;

class CGlassPassElement : public IPassElement {
  public:
    struct SGlassPassData {
        CGlassDecoration* decoration = nullptr;
        float alpha = 1.0F;
    };

    explicit CGlassPassElement(const SGlassPassData& data);

    std::vector<UP<IPassElement>> draw(Render::CRenderContext& ctx) override;
    bool needsLiveBlur(Render::CRenderContext& ctx) override;
    bool needsPrecomputeBlur(Render::CRenderContext& ctx) override;
    std::optional<CBox> boundingBox(Render::CRenderContext& ctx) override;
    std::optional<CBox> effectBox(Render::CRenderContext& ctx);
    bool disableSimplification(Render::CRenderContext& ctx) override;
    bool undiscardable(Render::CRenderContext& ctx) override;
    ePassElementType type() override;

    const char* passName() override {
        return "CGlassPassElement";
    }

  private:
    SGlassPassData m_data;
};
