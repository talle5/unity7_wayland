#pragma once
#include <functional>
#include <memory>

class Renderer2D;

namespace nux
{
class BaseTexture;

namespace animation
{
class Animation
{
    public:
    enum class State { Running, Stopped };
};
}
}

namespace unity::launcher
{

enum class IconType {
    NONE,
    BEGIN,
    HOME,
    HUD,
    FAVORITE,
    APPLICATION,
    EXPO,
    DESKTOP,
    PLACE,
    DEVICE,
    SPACER,
    TRASH,
    END
};

class LauncherIcon
{
public:
    // Dados físicos no ecrã
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_size = 48.0f;

    // Estados do motor
    bool m_hovered = false;
    unsigned int m_textureId = 0; // O ID do OpenGL para o ficheiro PNG
    std::string m_tooltipText;

// public:
    virtual ~LauncherIcon() = default;

    // Setters simples
    virtual void SetPosition(float x, float y) { m_x = x; m_y = y; }
    virtual void SetSize(float size) { m_size = size; }
    virtual void SetHovered(bool hovered) { m_hovered = hovered; }
    virtual void SetTexture(unsigned int tex) { m_textureId = tex; }

    // A única função virtual pura que realmente importa:
    virtual void Draw(Renderer2D& renderer) = 0;
};

} // namespace unity::launcher
