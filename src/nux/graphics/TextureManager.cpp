#include "TextureManager.h"

#include <lunasvg.h>

#include <algorithm>
#include <cctype>
#include <iostream>
#include <optional>
#include <vector>

#include "stb_image.h"

namespace nux {
namespace {
bool HasSvgExtension(std::string_view path) {
    if (path.size() < 4) {
        return false;
    }
    auto const ext = path.substr(path.size() - 4);
    return std::tolower(static_cast<unsigned char>(ext[0])) == '.' &&
           std::tolower(static_cast<unsigned char>(ext[1])) == 's' &&
           std::tolower(static_cast<unsigned char>(ext[2])) == 'v' &&
           std::tolower(static_cast<unsigned char>(ext[3])) == 'g';
}
inline void HashCombine(std::size_t& seed, std::size_t val) noexcept {
    seed ^= val + 0x9e3779b97f4a7c15ull + (seed << 6) + (seed >> 2);
}
}  // namespace
std::size_t TextureManager::TextureKeyHash::Hash(std::string_view path, uint16_t w, uint16_t h,
                                                 bool repeat) noexcept {
    std::size_t seed = std::hash<std::string_view>{}(path);
    HashCombine(seed, static_cast<std::size_t>(w));
    HashCombine(seed, static_cast<std::size_t>(h));
    HashCombine(seed, static_cast<std::size_t>(repeat ? 1 : 0));
    return seed;
}
TextureManager& TextureManager::Instance() {
    static TextureManager instance;
    return instance;
}
TextureManager::TextureManager() {
    // Slot 0 is reserved as kInvalidTextureId.
    entries_.emplace_back();
}
TextureManager::AtlasPage* TextureManager::CreateAtlasPage() {
    GLuint tex = 0;
    glGenTextures(1, &tex);
    if (!tex) {
        return nullptr;
    }
    glBindTexture(GL_TEXTURE_2D, tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    std::vector<unsigned char> zero_data(static_cast<std::size_t>(kAtlasSize * kAtlasSize * 4), 0);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, kAtlasSize, kAtlasSize, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 zero_data.data());
    atlas_pages_.push_back(AtlasPage{.gl_id = tex});
    std::cout << "[Unity-TexMgr] Created atlas "
                 "page #"
              << atlas_pages_.size() << " (" << kAtlasSize << "x" << kAtlasSize << ")" << std::endl;
    return &atlas_pages_.back();
}
TextureManager::AtlasPage* TextureManager::AllocateInAtlas(int w, int h, int& out_x, int& out_y) {
    for (auto& page : atlas_pages_) {
        if (page.cursor_x + w + kAtlasPadding > kAtlasSize) {
            page.cursor_x = kAtlasPadding;
            page.cursor_y += page.row_height + kAtlasPadding;
            page.row_height = 0;
        }
        if (page.cursor_y + h + kAtlasPadding <= kAtlasSize) {
            out_x = page.cursor_x;
            out_y = page.cursor_y;
            page.cursor_x += w + kAtlasPadding;
            page.row_height = std::max(page.row_height, h);
            return &page;
        }
    }
    AtlasPage* page = CreateAtlasPage();
    if (!page) {
        return nullptr;
    }
    out_x = page->cursor_x;
    out_y = page->cursor_y;
    page->cursor_x += w + kAtlasPadding;
    page->row_height = std::max(page->row_height, h);
    return page;
}
TextureId TextureManager::UploadDedicated(int w, int h, unsigned char const* rgba, bool repeat) {
    GLuint tex = 0;
    glGenTextures(1, &tex);
    if (!tex) {
        return kInvalidTextureId;
    }
    GLint const wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
    glBindTexture(GL_TEXTURE_2D, tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    dedicated_textures_.push_back(tex);
    TextureId const id = static_cast<TextureId>(entries_.size());
    entries_.push_back(TextureEntry{
        .gl_id = tex,
        .width = static_cast<uint16_t>(w),
        .height = static_cast<uint16_t>(h),
        .u0 = 0.0f,
        .v0 = 0.0f,
        .u1 = 1.0f,
        .v1 = 1.0f,
        .in_atlas = false,
        .repeat = repeat,
    });
    return id;
}
TextureId TextureManager::UploadRGBA(int w, int h, unsigned char const* rgba, bool repeat) {
    if (!rgba || w <= 0 || h <= 0) {
        return kInvalidTextureId;
    }
    if (!repeat && w <= kMaxAtlasItemSize && h <= kMaxAtlasItemSize) {
        int ax = 0;
        int ay = 0;
        if (auto page = AllocateInAtlas(w, h, ax, ay)) {
            glBindTexture(GL_TEXTURE_2D, page->gl_id);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexSubImage2D(GL_TEXTURE_2D, 0, ax, ay, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
            float const inv = 1.0f / static_cast<float>(kAtlasSize);
            TextureId const id = static_cast<TextureId>(entries_.size());
            entries_.push_back(TextureEntry{
                .gl_id = page->gl_id,
                .width = static_cast<uint16_t>(w),
                .height = static_cast<uint16_t>(h),
                .u0 = static_cast<float>(ax) * inv,
                .v0 = static_cast<float>(ay) * inv,
                .u1 = static_cast<float>(ax + w) * inv,
                .v1 = static_cast<float>(ay + h) * inv,
                .in_atlas = true,
                .repeat = false,
            });
            ++atlas_items_;
            return id;
        }
    }
    return UploadDedicated(w, h, rgba, repeat);
}
TextureId TextureManager::CreateFromRGBA(int width, int height, unsigned char const* rgba,
                                         bool repeat) {
    return UploadRGBA(width, height, rgba, repeat);
}
TextureId TextureManager::Load(std::string_view path, int target_w, int target_h, bool repeat) {
    if (path.empty()) {
        return kInvalidTextureId;
    }
    TextureKeyView const view{
        .path = path,
        .target_w = static_cast<uint16_t>(std::max(0, target_w)),
        .target_h = static_cast<uint16_t>(std::max(0, target_h)),
        .repeat = repeat,
    };
    if (auto it = cache_.find(view); it != cache_.end()) {
        ++cache_hits_;
        return it->second;
    }
    std::string const path_str(path);
    TextureId id = kInvalidTextureId;
    if (HasSvgExtension(path)) {
        auto doc = lunasvg::Document::loadFromFile(path_str);
        if (!doc) {
            std::cerr << "[Unity-TexMgr] Falha "
                         "ao carregar SVG via "
                         "lunasvg: "
                      << path_str << std::endl;
            return kInvalidTextureId;
        }
        auto bitmap = doc->renderToBitmap(target_w, target_h, 0x00000000);
        if (bitmap.isNull() || bitmap.width() <= 0 || bitmap.height() <= 0) {
            std::cerr << "[Unity-TexMgr] Falha "
                         "ao rasterizar SVG "
                         "via lunasvg: "
                      << path_str << std::endl;
            return kInvalidTextureId;
        }
        bitmap.convertToRGBA();
        id = UploadRGBA(bitmap.width(), bitmap.height(), bitmap.data(), repeat);
    } else {
        int w = 0;
        int h = 0;
        int channels = 0;
        unsigned char* pixels = stbi_load(path_str.c_str(), &w, &h, &channels, 4);
        if (!pixels) {
            std::cerr << "[Unity-TexMgr] Falha "
                         "ao carregar imagem "
                         "via stb_image: "
                      << path_str << std::endl;
            return kInvalidTextureId;
        }
        id = UploadRGBA(w, h, pixels, repeat);
        stbi_image_free(pixels);
    }
    if (id != kInvalidTextureId) {
        cache_.emplace(
            TextureKey{
                .path = path_str,
                .target_w = view.target_w,
                .target_h = view.target_h,
                .repeat = repeat,
            },
            id);
    }
    return id;
}
void TextureManager::ShutdownGL() {
    for (auto const& page : atlas_pages_) {
        if (page.gl_id) {
            glDeleteTextures(1, &page.gl_id);
        }
    }
    for (GLuint const tex : dedicated_textures_) {
        if (tex) {
            glDeleteTextures(1, &tex);
        }
    }
    atlas_pages_.clear();
    dedicated_textures_.clear();
    cache_.clear();
    entries_.clear();
    entries_.emplace_back();  // preserve slot 0
                              // sentinel
    cache_hits_ = 0;
    atlas_items_ = 0;
}
}  // namespace nux
