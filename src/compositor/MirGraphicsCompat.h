#pragma once

// The installed Mir platform header includes Boost.Program_options even though
// these renderer sources only need the small interfaces below. Keep these
// declarations aligned with mir/graphics/platform.h for the linked Mir ABI.
#include <mir/geometry/size.h>

#include <cstdint>
#include <memory>

namespace mir::graphics {

class Buffer;
class DisplaySink;
class GraphicBufferAllocator;
struct GLConfig;

namespace probe {
using Result = std::uint32_t;
}

class Framebuffer {
public:
    virtual ~Framebuffer() = default;
    virtual auto size() const -> mir::geometry::Size = 0;

    Framebuffer() = default;
    Framebuffer(Framebuffer const&) = delete;
    auto operator=(Framebuffer const&) -> Framebuffer& = delete;
};

class RenderingProvider {
public:
    class Tag {
    public:
        Tag() = default;
        virtual ~Tag() = default;
    };

    virtual ~RenderingProvider() = default;

    class FramebufferProvider {
    public:
        FramebufferProvider() = default;
        virtual ~FramebufferProvider() = default;
        FramebufferProvider(FramebufferProvider const&) = delete;
        auto operator=(FramebufferProvider const&) -> FramebufferProvider& = delete;
        virtual auto buffer_to_framebuffer(std::shared_ptr<Buffer> buffer)
            -> std::unique_ptr<Framebuffer> = 0;
    };

    virtual auto suitability_for_display(DisplaySink& sink) -> probe::Result = 0;
    virtual auto suitability_for_allocator(std::shared_ptr<GraphicBufferAllocator> const& target)
        -> probe::Result = 0;
    virtual auto make_framebuffer_provider(DisplaySink& sink)
        -> std::unique_ptr<FramebufferProvider> = 0;
};

namespace gl {
class OutputSurface;
class Texture;
}  // namespace gl

class GLRenderingProvider : public RenderingProvider {
public:
    class Tag : public RenderingProvider::Tag {};

    virtual auto as_texture(std::shared_ptr<Buffer> buffer) -> std::shared_ptr<gl::Texture> = 0;
    virtual auto surface_for_sink(DisplaySink& sink, GLConfig const& config)
        -> std::unique_ptr<gl::OutputSurface> = 0;
};

}  // namespace mir::graphics
