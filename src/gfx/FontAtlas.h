#pragma once

#include <ft2build.h>
#include FT_FREETYPE_H

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace nux {

struct BakedGlyph {
    float x0 = 0.0f;
    float y0 = 0.0f;
    float x1 = 0.0f;
    float y1 = 0.0f;
    float u0 = 0.0f;
    float v0 = 0.0f;
    float u1 = 0.0f;
    float v1 = 0.0f;
    float advance = 0.0f;
};

/**
 * Shared FreeType2 font atlas (ASCII + Latin-1 / Portuguese UTF-8 codepoints).
 * Header-only with zero OpenGL headers so both GLES3 (unity-gfx) and GLES2
 * (compositor SsdRenderer) can reuse Mir's already-loaded libfreetype.so.6.
 */
class FontAtlas {
public:
    static constexpr int kAtlasSize = 512;
    static constexpr int kPadding = 1;

    static char32_t NextUtf8(std::string_view text, std::size_t& idx) noexcept {
        if (idx >= text.size()) {
            return 0;
        }
        unsigned char const c0 = static_cast<unsigned char>(text[idx++]);
        if (c0 < 0x80) {
            return c0;
        }
        if ((c0 & 0xE0) == 0xC0 && idx < text.size()) {
            unsigned char const c1 = static_cast<unsigned char>(text[idx++]);
            return ((c0 & 0x1Fu) << 6) | (c1 & 0x3Fu);
        }
        if ((c0 & 0xF0) == 0xE0 && idx + 1 < text.size()) {
            unsigned char const c1 = static_cast<unsigned char>(text[idx++]);
            unsigned char const c2 = static_cast<unsigned char>(text[idx++]);
            return ((c0 & 0x0Fu) << 12) | ((c1 & 0x3Fu) << 6) | (c2 & 0x3Fu);
        }
        if ((c0 & 0xF8) == 0xF0 && idx + 2 < text.size()) {
            unsigned char const c1 = static_cast<unsigned char>(text[idx++]);
            unsigned char const c2 = static_cast<unsigned char>(text[idx++]);
            unsigned char const c3 = static_cast<unsigned char>(text[idx++]);
            return ((c0 & 0x07u) << 18) | ((c1 & 0x3Fu) << 12) | ((c2 & 0x3Fu) << 6) |
                   (c3 & 0x3Fu);
        }
        return '?';
    }

    bool Load(std::string const& ttf_path, float pixel_height, bool rgba_white_alpha,
              std::vector<unsigned char>& out_pixels) {
        FT_Library ft = nullptr;
        if (FT_Init_FreeType(&ft) != 0) {
            std::cerr << "[Unity-Font] FT_Init_FreeType failed" << std::endl;
            return false;
        }

        FT_Face face = nullptr;
        if (FT_New_Face(ft, ttf_path.c_str(), 0, &face) != 0) {
            std::cerr << "[Unity-Font] FT_New_Face failed for: " << ttf_path << std::endl;
            FT_Done_FreeType(ft);
            return false;
        }

        FT_Set_Pixel_Sizes(face, 0, static_cast<FT_UInt>(std::max(1.0f, std::round(pixel_height))));

        std::vector<unsigned char> gray(static_cast<std::size_t>(kAtlasSize * kAtlasSize), 0);
        glyphs_.clear();

        int pen_x = kPadding;
        int pen_y = kPadding;
        int row_h = 0;
        float const inv = 1.0f / static_cast<float>(kAtlasSize);

        for (char32_t cp = 32; cp <= 255; ++cp) {
            if (cp >= 127 && cp < 160) {
                continue;
            }
            if (FT_Load_Char(face, cp, FT_LOAD_RENDER) != 0) {
                continue;
            }
            FT_GlyphSlot g = face->glyph;
            int const gw = static_cast<int>(g->bitmap.width);
            int const gh = static_cast<int>(g->bitmap.rows);

            if (pen_x + gw + kPadding > kAtlasSize) {
                pen_x = kPadding;
                pen_y += row_h + kPadding;
                row_h = 0;
            }
            if (pen_y + gh + kPadding > kAtlasSize) {
                break;
            }

            for (int r = 0; r < gh; ++r) {
                unsigned char const* src = g->bitmap.buffer + r * g->bitmap.pitch;
                unsigned char* dst =
                    gray.data() + static_cast<std::size_t>((pen_y + r) * kAtlasSize + pen_x);
                std::copy_n(src, gw, dst);
            }

            BakedGlyph bg{};
            bg.x0 = static_cast<float>(g->bitmap_left);
            bg.y0 = -static_cast<float>(g->bitmap_top);
            bg.x1 = bg.x0 + static_cast<float>(gw);
            bg.y1 = bg.y0 + static_cast<float>(gh);
            bg.u0 = static_cast<float>(pen_x) * inv;
            bg.v0 = static_cast<float>(pen_y) * inv;
            bg.u1 = static_cast<float>(pen_x + gw) * inv;
            bg.v1 = static_cast<float>(pen_y + gh) * inv;
            bg.advance = static_cast<float>(g->advance.x) / 64.0f;
            glyphs_.emplace(cp, bg);

            pen_x += gw + kPadding;
            row_h = std::max(row_h, gh);
        }

        if (face->size && face->size->metrics.ascender != 0) {
            ascent_ = static_cast<float>(face->size->metrics.ascender) / 64.0f;
        } else {
            ascent_ = pixel_height * 0.8f;
        }
        pixel_height_ = pixel_height;
        loaded_ = true;

        FT_Done_Face(face);
        FT_Done_FreeType(ft);

        if (rgba_white_alpha) {
            out_pixels.assign(gray.size() * 4, 255);
            for (std::size_t i = 0; i < gray.size(); ++i) {
                out_pixels[i * 4 + 3] = gray[i];
            }
        } else {
            out_pixels = std::move(gray);
        }
        return true;
    }

    [[nodiscard]] BakedGlyph const* GetGlyph(char32_t cp) const noexcept {
        if (auto it = glyphs_.find(cp); it != glyphs_.end()) {
            return &it->second;
        }
        if (auto it = glyphs_.find('?'); it != glyphs_.end()) {
            return &it->second;
        }
        return nullptr;
    }

    [[nodiscard]] float MeasureWidth(std::string_view text) const noexcept {
        if (!loaded_) {
            return 0.0f;
        }
        float w = 0.0f;
        std::size_t i = 0;
        while (i < text.size()) {
            char32_t const cp = NextUtf8(text, i);
            if (auto const* g = GetGlyph(cp)) {
                w += g->advance;
            }
        }
        return w;
    }

    [[nodiscard]] float Ascent() const noexcept {
        return ascent_;
    }
    [[nodiscard]] float PixelHeight() const noexcept {
        return pixel_height_;
    }
    [[nodiscard]] bool IsLoaded() const noexcept {
        return loaded_;
    }

private:
    std::unordered_map<char32_t, BakedGlyph> glyphs_;
    float ascent_ = 0.0f;
    float pixel_height_ = 0.0f;
    bool loaded_ = false;
};

}  // namespace nux
