#pragma once

#include <lunasvg.h>

#include <iostream>
#include <string>

namespace nux {

/**
 * Shared lunasvg SVG-to-RGBA rasterizer used by both TextureManager (shell EGL
 * context) and SsdRenderer (Mir compositor GL context).
 */
inline lunasvg::Bitmap LoadSvgBitmapRGBA(std::string const& path, int target_w = 0,
                                         int target_h = 0) {
    auto doc = lunasvg::Document::loadFromFile(path);
    if (!doc) {
        std::cerr << "[Unity-SVG] Failed to load SVG: " << path << std::endl;
        return {};
    }
    auto bitmap = doc->renderToBitmap(target_w, target_h, 0x00000000);
    if (bitmap.isNull() || bitmap.width() <= 0 || bitmap.height() <= 0) {
        std::cerr << "[Unity-SVG] Failed to rasterize SVG: " << path << std::endl;
        return {};
    }
    bitmap.convertToRGBA();
    return bitmap;
}

}  // namespace nux
