#pragma once

#include <memory>
#include <string>

#include "View.h"

namespace nux {

class AbstractPaintLayer;
class Layout;

class BaseWindow : public View {
public:
    explicit BaseWindow(std::string window_name = "");
    ~BaseWindow() override;

    void Draw(GraphicsEngine& graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine& graphics_engine, bool force_draw) override;

    [[nodiscard]] Layout* GetLayout() const {
        return layout_.get();
    }

    void SetLayout(Layout* layout);
    void ShowWindow(bool visible);
    void SetGeometry(Geometry const& geo) override;
    void SetBackgroundLayer(AbstractPaintLayer* layer);
    void SetOpacity(float opacity);

private:
    std::string name_;
    std::unique_ptr<AbstractPaintLayer> paint_layer_;
    std::unique_ptr<Layout> layout_;
    float opacity_{1.0f};
};

}  // namespace nux
