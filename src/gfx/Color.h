#pragma once

#include <array>

namespace nux {

struct Color {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 1.0f;

    constexpr Color() = default;
    constexpr Color(float _r, float _g, float _b, float _a = 1.0f) : r(_r), g(_g), b(_b), a(_a) {}

    [[nodiscard]] constexpr Color WithAlpha(float alpha) const noexcept {
        return {r, g, b, alpha};
    }

    [[nodiscard]] constexpr float const* Data() const noexcept {
        return &r;
    }

    constexpr bool operator==(Color const&) const = default;
};

namespace colors {

// Base
inline constexpr Color Transparent{0.0f, 0.0f, 0.0f, 0.0f};
inline constexpr Color Black{0.0f, 0.0f, 0.0f, 1.0f};
inline constexpr Color White{1.0f, 1.0f, 1.0f, 1.0f};

// Brand & Text
inline constexpr Color UbuntuOrange{0.91f, 0.33f, 0.13f, 1.0f};
inline constexpr Color AmbianceText{0.875f, 0.859f, 0.824f, 1.0f};
inline constexpr Color AmbianceTextInactive{0.61f, 0.60f, 0.57f, 1.0f};
inline constexpr Color TextLight{0.95f, 0.94f, 0.92f, 1.0f};
inline constexpr Color TextMuted{0.82f, 0.76f, 0.80f, 1.0f};
inline constexpr Color TextDark{0.08f, 0.08f, 0.08f, 0.98f};
inline constexpr Color TextShadow{0.0f, 0.0f, 0.0f, 0.65f};

// Ambiance Chrome (Panel + SSD)
inline constexpr Color AmbianceTop{0.35f, 0.34f, 0.31f, 1.0f};
inline constexpr Color AmbianceBottom{0.235f, 0.231f, 0.216f, 1.0f};
inline constexpr Color AmbianceInactiveTop{0.27f, 0.265f, 0.25f, 0.98f};
inline constexpr Color AmbianceInactiveBottom{0.22f, 0.215f, 0.205f, 0.98f};
inline constexpr Color AmbianceFrameActive{0.15f, 0.145f, 0.135f, 0.95f};
inline constexpr Color AmbianceFrameInactive{0.22f, 0.215f, 0.205f, 0.95f};
inline constexpr Color PanelOverlayTop{0.20f, 0.08f, 0.16f, 1.0f};
inline constexpr Color PanelOverlayBottom{0.11f, 0.04f, 0.09f, 1.0f};
inline constexpr Color PanelOverlayFallback{0.08f, 0.06f, 0.09f, 0.45f};

// Aubergine Surfaces
inline constexpr Color LauncherTop{0.20f, 0.06f, 0.15f, 1.0f};
inline constexpr Color LauncherBottom{0.10f, 0.03f, 0.08f, 1.0f};
inline constexpr Color DashTop{0.19f, 0.05f, 0.14f, 1.0f};
inline constexpr Color DashBottom{0.10f, 0.03f, 0.08f, 1.0f};
inline constexpr Color DashFrameTint{1.0f, 0.90f, 0.82f, 1.0f};
inline constexpr Color QuicklistTint{0.06f, 0.03f, 0.04f, 0.58f};
inline constexpr Color SwitcherTint{0.18f, 0.07f, 0.16f, 0.72f};
inline constexpr Color SwitcherFill{0.14f, 0.05f, 0.12f, 0.74f};

// Wallpaper
inline constexpr Color WallpaperTop{0.294f, 0.078f, 0.239f, 1.0f};
inline constexpr Color WallpaperBottom{0.173f, 0.000f, 0.118f, 1.0f};
inline constexpr Color WallpaperWarmGlow{0.867f, 0.282f, 0.078f, 1.0f};
inline constexpr Color WallpaperMagentaGlow{0.550f, 0.125f, 0.360f, 0.18f};

// Icons & Palettes
inline constexpr Color IconDefaultBg{0.24f, 0.20f, 0.26f, 0.92f};
inline constexpr Color IconFilesBg{0.86f, 0.56f, 0.24f, 0.92f};
inline constexpr Color IconTerminalBg{0.28f, 0.09f, 0.22f, 0.95f};
inline constexpr Color IconSettingsBg{0.42f, 0.45f, 0.50f, 0.92f};
inline constexpr Color IconTrashBg{0.32f, 0.31f, 0.34f, 0.90f};

inline constexpr std::array<Color, 6> kDashTilePalette{{
    {0.42f, 0.24f, 0.36f, 0.85f},
    {0.32f, 0.36f, 0.44f, 0.85f},
    {0.56f, 0.30f, 0.18f, 0.85f},
    {0.28f, 0.40f, 0.36f, 0.85f},
    {0.46f, 0.34f, 0.22f, 0.85f},
    {0.36f, 0.26f, 0.42f, 0.85f},
}};

inline constexpr std::array<Color, 5> kAppIconPalette{{
    {0.24f, 0.36f, 0.56f, 0.92f},
    {0.56f, 0.28f, 0.20f, 0.92f},
    {0.22f, 0.45f, 0.36f, 0.92f},
    {0.46f, 0.24f, 0.44f, 0.92f},
    {0.50f, 0.38f, 0.18f, 0.92f},
}};

}  // namespace colors

}  // namespace nux
