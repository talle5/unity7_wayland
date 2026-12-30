#pragma once

#include <epoxy/gl.h>

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace nux {

struct TextureId {
    uint32_t value = 0;

    [[nodiscard]] explicit constexpr operator bool() const noexcept {
        return value != 0;
    }

    constexpr bool operator==(TextureId const&) const noexcept = default;
};
inline constexpr TextureId kInvalidTextureId{0};

struct TextureEntry {
    GLuint gl_id = 0;
    uint16_t width = 0;
    uint16_t height = 0;
    float u0 = 0.0f;
    float v0 = 0.0f;
    float u1 = 1.0f;
    float v1 = 1.0f;
    bool in_atlas = false;
    bool repeat = false;
};

class TextureManager {
public:
    static constexpr int kAtlasSize = 2048;
    static constexpr int kAtlasPadding = 2;
    static constexpr int kMaxAtlasItemSize = 128;

    static TextureManager& Instance();

    TextureManager();
    ~TextureManager() = default;

    TextureManager(TextureManager const&) = delete;
    TextureManager& operator=(TextureManager const&) = delete;

    // Cold path: loads from cache or disk (SVG via
    // lunasvg, raster via stb_image). Small
    // non-repeating textures (<= 128x128) are
    // packed into a shared 2048x2048 atlas.
    TextureId Load(std::string_view path, int target_w = 0, int target_h = 0, bool repeat = false);

    TextureId CreateFromColor(int width, int height, unsigned char const* Color,
                              bool repeat = false);

    // Hot path: O(1) direct array lookup, zero
    // hashing, zero refcounting.
    [[nodiscard]] TextureEntry const* Get(TextureId id) const {
        if (id.value == 0 || id.value >= entries_.size()) {
            return nullptr;
        }
        return &entries_[id.value];
    }

    // Frees all atlas pages, dedicated GL textures,
    // and cache entries. Must be called with an
    // active OpenGL context.
    void ShutdownGL();

    [[nodiscard]] std::size_t GetTextureCount() const {
        return entries_.size() > 1 ? entries_.size() - 1 : 0;
    }
    [[nodiscard]] std::size_t GetCacheHits() const {
        return cache_hits_;
    }
    [[nodiscard]] std::size_t GetAtlasPageCount() const {
        return atlas_pages_.size();
    }
    [[nodiscard]] std::size_t GetAtlasItemCount() const {
        return atlas_items_;
    }
    [[nodiscard]] std::size_t GetDedicatedTextureCount() const {
        return dedicated_textures_.size();
    }

private:
    struct TextureKey {
        std::string path;
        uint16_t target_w = 0;
        uint16_t target_h = 0;
        bool repeat = false;

        bool operator==(TextureKey const&) const = default;
    };

    struct TextureKeyView {
        std::string_view path;
        uint16_t target_w = 0;
        uint16_t target_h = 0;
        bool repeat = false;
    };

    friend bool operator==(TextureKey const& lhs, TextureKeyView const& rhs) noexcept {
        return lhs.target_w == rhs.target_w && lhs.target_h == rhs.target_h &&
               lhs.repeat == rhs.repeat && lhs.path == rhs.path;
    }

    friend bool operator==(TextureKeyView const& lhs, TextureKey const& rhs) noexcept {
        return rhs == lhs;
    }

    struct TextureKeyHash {
        using is_transparent = void;

        static std::size_t Hash(std::string_view path, uint16_t w, uint16_t h,
                                bool repeat) noexcept;

        std::size_t operator()(TextureKey const& k) const noexcept {
            return Hash(k.path, k.target_w, k.target_h, k.repeat);
        }

        std::size_t operator()(TextureKeyView const& k) const noexcept {
            return Hash(k.path, k.target_w, k.target_h, k.repeat);
        }
    };

    struct AtlasPage {
        GLuint gl_id = 0;
        int cursor_x = kAtlasPadding;
        int cursor_y = kAtlasPadding;
        int row_height = 0;
    };

    AtlasPage* AllocateInAtlas(int w, int h, int& out_x, int& out_y);
    AtlasPage* CreateAtlasPage();
    TextureId UploadDedicated(int w, int h, unsigned char const* Color, bool repeat);
    TextureId UploadColor(int w, int h, unsigned char const* Color, bool repeat);

    std::vector<TextureEntry> entries_;
    std::vector<AtlasPage> atlas_pages_;
    std::vector<GLuint> dedicated_textures_;
    std::unordered_map<TextureKey, TextureId, TextureKeyHash, std::equal_to<>> cache_;

    std::size_t cache_hits_ = 0;
    std::size_t atlas_items_ = 0;
};

}  // namespace nux
