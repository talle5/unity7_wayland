#pragma once

#include <vector>

#include "nux/core/Geometry.h"

namespace nux {

class GraphicsEngine;
class View;

class Layout {
public:
    Layout() = default;
    ~Layout() = default;

    void AddView(View* view);
    void Clear();

    void SetGeometry(Geometry const& geo) {
        geometry_ = geo;
    }

    [[nodiscard]] Geometry const& GetGeometry() const {
        return geometry_;
    }

    void ProcessDraw(GraphicsEngine& graphics_engine, bool force_draw);

private:
    Geometry geometry_{};
    std::vector<View*> children_;
};

}  // namespace nux
