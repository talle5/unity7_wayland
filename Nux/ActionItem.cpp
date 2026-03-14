

#include "ActionItem.h"

#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "Area.h"
#include "../NuxGraphics/GraphicsEngine.h"
#include "InputArea.h"
#include "Rect.h"
#include "Theme.h"
#include "Utils.h"

namespace nux
{

(ActionItem);

ActionItem::ActionItem(const char *label, int UserValue)
    : m_UserValue(UserValue), m_Label(""), m_IsActivated(true), m_Menu(0), m_Enable(true)
{
    m_Icon = 0;
    SetLabel(label);
}

ActionItem::~ActionItem() {}

void ActionItem::DrawAsMenuItem(GraphicsEngine &graphics_engine, InputArea &area,
                                bool is_highlighted, bool )
{
    Geometry geo = area.GetGeometry();
    Geometry icon_geo(0, 0, 20, 20);
    Geometry text_geo = geo;

    text_geo.OffsetPosition(24, 2);
    text_geo.OffsetSize(2 * 24, 2 * 2);

    icon_geo.SetX(geo.x + 2);
    icon_geo.SetY(geo.y + 2);

    const char *label = GetLabel();

    if (is_highlighted) {
        GetPainter().Paint2DQuadColor(graphics_engine, geo, RGB(COLOR_FOREGROUND_SECONDARY));
    }

    if (m_Icon)
        GetPainter().Draw2DTextureAligned(graphics_engine, m_Icon, icon_geo,
                                          TextureAlignmentStyle(eTACenter, eTACenter));

    GetPainter().PaintTextLineStatic(graphics_engine, GetSysFont(), text_geo, std::string(label),
                                     RGB(0xFF000000), eAlignTextLeft);
}

void ActionItem::DrawAsToolButton(GraphicsEngine &graphics_engine, InputArea &area)
{
    Geometry base = area.GetGeometry();

    if (area.IsMouseOwner()) {
        if (area.IsMouseInside()) {
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BACKGROUND_SECONDARY),
                                    eSHAPE_CORNER_ROUND2);
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BLACK),
                                    eSTROKE_CORNER_ROUND2);
        } else {
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_FOREGROUND_PRIMARY),
                                    eSHAPE_CORNER_ROUND2);
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BLACK),
                                    eSTROKE_CORNER_ROUND2);
        }
    } else {
        if (area.IsMouseInside() ) {
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_FOREGROUND_PRIMARY),
                                    eSHAPE_CORNER_ROUND2);
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BLACK),
                                    eSTROKE_CORNER_ROUND2);
        } else {
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BACKGROUND_SECONDARY),
                                    eSHAPE_CORNER_ROUND2);
            GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_BLACK),
                                    eSTROKE_CORNER_ROUND2);
        }
    }

    GetPainter().Draw2DTextureAligned(graphics_engine, m_Icon, base,
                                      TextureAlignmentStyle(eTACenter, eTACenter));
}

void ActionItem::Activate(bool b) { m_IsActivated = b; }

void ActionItem::Trigger() const { sigAction.emit(); }

void ActionItem::Enable(bool b) { m_Enable = b; }

bool ActionItem::isEnabled() const { return m_Enable; }

void ActionItem::SetLabel(const char *label) { m_Label = label; }

const char *ActionItem::GetLabel() const { return m_Label.c_str(); }

void ActionItem::SetIcon(const IOpenGLBaseTexture *icon)
{
    if (m_Icon)
        m_Icon->m_Icon = icon->Clone();
}


const IOpenGLBaseTexture *ActionItem::GetIcon() { return m_Icon; }

}
