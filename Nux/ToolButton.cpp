

#include "ToolButton.h"
#include "ActionItem.h"
#include "GraphicsEngine.h"

#include "NuxCore.h"

#include "NuxGraphics/GLTextureResourceManager.h"
#include "Theme.h"
#include "Utils.h"

namespace nux
{

ToolButton::ToolButton(const char *BitmapFilename) : View() 
{
    m_Texture = nux::GraphicsEngine::GetPtr().GetGpuDevice()->CreateSystemCapableTexture();

    if (BitmapFilename)
        m_Texture->Update(BitmapFilename);


    SetBaseString("ToolButton");


    mouse_click.connect([this](auto const([this](auto const&... args) { ToolButton::EmitClick(args...); })... args) { ToolButton::EmitClick(args...); });
    mouse_double_click.connect([this](auto const([this](auto const&... args) { ToolButton::RecvMouseDoubleClick(args...); })... args) { ToolButton::RecvMouseDoubleClick(args...); });
    mouse_down.connect([this](auto const([this](auto const&... args) { ToolButton::RecvMouseDown(args...); })... args) { ToolButton::RecvMouseDown(args...); });
    mouse_up.connect([this](auto const([this](auto const&... args) { ToolButton::RecvMouseUp(args...); })... args) { ToolButton::RecvMouseUp(args...); });
    mouse_enter.connect([this](auto const([this](auto const&... args) { ToolButton::RecvMouseEnter(args...); })... args) { ToolButton::RecvMouseEnter(args...); });
    mouse_leave.connect([this](auto const([this](auto const&... args) { ToolButton::RecvMouseLeave(args...); })... args) { ToolButton::RecvMouseLeave(args...); });

    SetMinimumSize(28, 28);
    SetGeometry(Geometry(0, 0, 24, 24));
}

ToolButton::~ToolButton() = default;

void ToolButton::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();

    if (IsMouseInside() && !IsMouseOwner()) {
        GetPainter().PaintBackground(graphics_engine, base);
        GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BACKGROUND_SECONDARY),
                                eSHAPE_CORNER_ROUND2);
    } else if (IsMouseOwner()) {
        GetPainter().PaintBackground(graphics_engine, base);
        GetPainter().PaintShape(graphics_engine, base, RGB(0xFF2A2A2A), eSHAPE_CORNER_ROUND2);
    } else {
        GetPainter().PaintBackground(graphics_engine, base);
        GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BACKGROUND_PRIMARY),
                                eSHAPE_CORNER_ROUND2);
    }

    if (m_Texture)
        GetPainter().Draw2DTextureAligned(graphics_engine, m_Texture, base,
                                          TextureAlignmentStyle(eTACenter, eTACenter));
}

void ToolButton::DrawContent(GraphicsEngine & , bool ) {}

void ToolButton::SetState(bool ) {}

void ToolButton::SetBitmap(const IOpenGLBaseTexture *Texture)
{
    nuxAssert(Texture);
    if ((Texture) == nullptr)
        return;

    if (m_Texture)
        m_Texture->m_Texture = Texture->Clone();
}

void ToolButton::EmitClick(int , int , unsigned long ,
                           unsigned long )
{
    sigClick.emit();
    if (m_ActionItem)
        m_ActionItem->Trigger();
}

void ToolButton::RecvMouseDoubleClick(int , int , unsigned long ,
                                      unsigned long )
{
}

void ToolButton::RecvMouseDown(int , int , unsigned long ,
                               unsigned long )
{
}

void ToolButton::RecvMouseUp(int , int , unsigned long ,
                             unsigned long )
{
}

void ToolButton::RecvMouseEnter(int , int , unsigned long ,
                                unsigned long )
{
}

void ToolButton::RecvMouseLeave(int , int , unsigned long ,
                                unsigned long )
{
}

void ToolButton::SetAction(ActionItem *action) { m_ActionItem = action; }

}
