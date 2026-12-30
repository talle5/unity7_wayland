#pragma once

#include <GLES2/gl2.h>
#include <mir/geometry/rectangle.h>
#include <mir/renderer/gl/gl_surface.h>
#include <mir/renderer/renderer.h>
#include <mir/renderers/gl/renderer.h>

#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "DualKawasePass.h"
#include "SsdRenderer.h"
#include "SurfaceRenderer.h"

namespace unity::compositor {

class UnityBlurBridge {
public:
    void SetRegion(BlurRegion region);
    void ClearRegion(std::string const& tag);
    [[nodiscard]] std::vector<BlurRegion> Snapshot() const;

    void SetDecorations(std::vector<WindowDecoration> decorations);
    [[nodiscard]] std::vector<WindowDecoration> SnapshotDecorations() const;

private:
    mutable std::mutex mutex_;
    std::vector<BlurRegion> regions_;
    std::vector<WindowDecoration> decorations_;
};

class BlurProxyOutputSurface;

/**
 * Orchestrates Mir's GL renderer with a Dual Kawase backdrop blur pass
 * (`DualKawasePass`) and Ambiance server-side window decorations (`SsdRenderer`).
 */
class UnityBlurRenderer : public mir::renderer::Renderer {
public:
    static constexpr int kPyramidLevels = DualKawasePass::kPyramidLevels;

    UnityBlurRenderer(std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider,
                      std::unique_ptr<mir::graphics::gl::OutputSurface> output,
                      std::shared_ptr<UnityBlurBridge> blur_bridge);
    ~UnityBlurRenderer() override;

    void set_viewport(mir::geometry::Rectangle const& rect) override;
    void set_output_transform(glm::mat2 const& transform) override;
    void set_output_filter(MirOutputFilter filter) override;
    auto render(mir::graphics::RenderableList const& renderables) const
        -> mir::graphics::FramebufferPtr override;
    void suspend() override;

private:
    void RenderBackdropWithDecorations(mir::graphics::RenderableList const& backdrop_list,
                                       std::vector<WindowDecoration> const& decorations, int out_w,
                                       int out_h) const;

    std::shared_ptr<UnityBlurBridge> blur_bridge_;
    mir::graphics::gl::OutputSurface* real_output_ = nullptr;  // owned by proxy_
    BlurProxyOutputSurface* proxy_ = nullptr;                  // owned by inner_
    mir::renderer::gl::Renderer inner_;

    mir::geometry::Rectangle viewport_{};

    DualKawasePass blur_pass_;
    SsdRenderer ssd_renderer_;
    SurfaceRenderer surface_renderer_;
};

}  // namespace unity::compositor
