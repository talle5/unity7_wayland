#pragma once

#include <GLES2/gl2.h>

#include <memory>

namespace mir::graphics {
class GLRenderingProvider;
class Renderable;
}  // namespace mir::graphics

namespace unity::compositor {

/**
 * Draws individual Mir renderables using Mir's exported GL texture/shader API
 * (`GLRenderingProvider::as_texture` + `ProgramFactory`), enabling exact
 * back-to-front interleaving with Ambiance SSD decorations in a single pass.
 */
class SurfaceRenderer {
public:
    explicit SurfaceRenderer(std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider);
    ~SurfaceRenderer();

    void Draw(mir::graphics::Renderable const& renderable, int out_w, int out_h,
              GLuint quad_vbo) const;
    void ReleaseGLResources() const;

private:
    class ProgramFactoryImpl;

    std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider_;
    std::unique_ptr<ProgramFactoryImpl> factory_;
};

}  // namespace unity::compositor
