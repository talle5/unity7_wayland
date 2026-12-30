#pragma once

#include "nux/core/Rect.h"
#include "nux/core/Size.h"

namespace nux {

class GraphicsEngine;

class View {
public:
    View() = default;
    virtual ~View();

    [[nodiscard]] Geometry const& GetGeometry() const {
        return geometry_;
    }

    virtual void SetGeometry(Geometry const& geo) {
        geometry_ = geo;
    }

    void SetGeometry(int x, int y, int w, int h) {
        SetGeometry(Geometry(x, y, w, h));
    }

    void SetMinimumSize(int w, int h) {
        min_size_ = Size(w, h);
    }

    void SetMaximumSize(int w, int h) {
        max_size_ = Size(w, h);
    }

    void SetMinimumHeight(int h) {
        min_size_.height = h;
    }

    [[nodiscard]] Size GetMinimumSize() const {
        return min_size_;
    }

    [[nodiscard]] Size GetMaximumSize() const {
        return max_size_;
    }

    void SetVisible(bool visible) {
        visible_ = visible;
    }

    [[nodiscard]] bool IsVisible() const {
        return visible_;
    }

    virtual void ProcessDraw(GraphicsEngine& graphics_engine, bool force_draw);

protected:
    virtual void Draw(GraphicsEngine& graphics_engine, bool force_draw) {}
    virtual void DrawContent(GraphicsEngine& graphics_engine, bool force_draw) {}

private:
    Geometry geometry_{0, 0, 1, 1};
    Size min_size_{1, 1};
    Size max_size_{32767, 32767};
    bool visible_{true};
};

}  // namespace nux
