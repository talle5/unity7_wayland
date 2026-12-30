#pragma once

#include <cstdint>
#include <string>

#include "Geometry.h"

namespace nux {

class GraphicsEngine;

class View {
public:
    View() = default;
    virtual ~View() = default;

    virtual void ProcessDraw(GraphicsEngine& graphics_engine, bool force_draw) {
        Draw(graphics_engine, force_draw);
        DrawContent(graphics_engine, force_draw);
    }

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

    void SetVisible(bool visible) {
        visible_ = visible;
    }

    [[nodiscard]] bool IsVisible() const {
        return visible_;
    }

    virtual void LoadTextures(std::string const& /*resources_dir*/) {}
    virtual void ReleaseTextures() {}
    virtual void Resize(int /*width*/, int /*height*/) {}

    virtual bool HandleMouseMove(float /*x*/, float /*y*/) {
        return false;
    }
    virtual bool HandleMouseLeave() {
        return false;
    }
    virtual bool HandleMouseClick(float /*x*/, float /*y*/) {
        return false;
    }
    virtual bool HandleMouseButton(float /*x*/, float /*y*/, bool /*pressed*/, uint32_t /*time*/) {
        return false;
    }
    virtual bool HandleRightClick(float /*x*/, float /*y*/) {
        return false;
    }
    virtual bool HandleScroll(double /*delta_y*/) {
        return false;
    }
    virtual bool HandleKeyPress(uint32_t /*keyval*/, uint32_t /*unicode*/) {
        return false;
    }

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
