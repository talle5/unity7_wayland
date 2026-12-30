#pragma once

#include <memory>
#include <string>

#include "View.h"

namespace nux {

class Layout;

class BaseWindow : public View {
public:
    explicit BaseWindow(std::string window_name = "");
    ~BaseWindow() override;

    void DrawContent(GraphicsEngine& graphics_engine, bool force_draw) override;
    void SetLayout(Layout* layout);
    void ShowWindow(bool visible);
    void SetGeometry(Geometry const& geo) override;

private:
    std::string name_;
    std::unique_ptr<Layout> layout_;
};

}  // namespace nux
