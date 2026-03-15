

#include "FileSelector.h"


#include <epoxy/gl_generated.h>

namespace nux
{

RGB FILESELECTOR_BUTTON_COLOR           = RGB(0xFF4D4D4D);
RGB FILESELECTOR_BUTTON_MOUSEOVER_COLOR = RGB(0xFF222222);

FileSelector::FileSelector()) : View()
{
    m_hlayout         = new HLayout();
    m_OpenButton      = new Button("");
    m_FileEditTextBox = new EditTextBox("");

    m_hlayout->AddView(m_FileEditTextBox, 1, eCenter);
    m_hlayout->AddView(m_OpenButton, 0, eCenter);


    m_OpenButton->SetMinimumWidth(20);

    m_OpenButton->mouse_enter.connect([this](auto const([this](auto const&... args) { FileSelector::RecvMouseEnter(args...); })... args) { FileSelector::RecvMouseEnter(args...); });
    m_OpenButton->mouse_leave.connect([this](auto const([this](auto const&... args) { FileSelector::RecvMouseLeave(args...); })... args) { FileSelector::RecvMouseLeave(args...); });
    m_OpenButton->mouse_click.connect([this](auto const([this](auto const&... args) { FileSelector::RecvOpenButtonClick(args...); })... args) { FileSelector::RecvOpenButtonClick(args...); });

    SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);
    SetLayout(m_hlayout);

    std::string Path = NUX_FINDRESOURCELOCATION("Icons/Folder-16x16.png");
    m_Texture        = nux::GraphicsEngine::GetInstance().GetGpuDevice()->CreateSystemCapableTexture();
    m_Texture->Update(Path.c_str());
}

FileSelector::~FileSelector() {}

void FileSelector::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();

    GetPainter().PaintBackground(graphics_engine, base);

    if (m_OpenButton->IsMouseInside()) {

        GetPainter().PaintShapeCorner(graphics_engine, m_OpenButton->GetGeometry(),
                                      FILESELECTOR_BUTTON_MOUSEOVER_COLOR, eSHAPE_CORNER_ROUND4,
                                      eCornerTopRight | eCornerBottomRight, false);
    } else {
        GetPainter().PaintShapeCorner(graphics_engine, m_OpenButton->GetGeometry(),
                                      FILESELECTOR_BUTTON_COLOR, eSHAPE_CORNER_ROUND4,
                                      eCornerTopRight | eCornerBottomRight, false);
    }

    GeometryPositioning gp(eHACenter, eVACenter);
    Geometry TextureGeo = Geometry(0, 0, m_Texture->GetWidth(), m_Texture->GetHeight());
    Geometry GeoPo      = ComputeGeometryPositioning(m_OpenButton->GetGeometry(), TextureGeo, gp);

    nux::GraphicsEngine::GetInstance().GetGraphicsEngine()->GetRenderStates().SetBlend(true, GL_SRC_ALPHA,
                                                                          GL_ONE_MINUS_SRC_ALPHA);
    nux::GraphicsEngine::GetInstance().GetGraphicsEngine()->GetRenderStates().SetColorMask(true, true, true,
                                                                              false);

    nux::TexCoordXForm texxform;
    graphics_engine.QRP_1Tex(GeoPo.x, GeoPo.y, GeoPo.width, GeoPo.height,
                             m_Texture->GetDeviceTexture(), texxform, nux::color::White);

    nux::GraphicsEngine::GetInstance().GetGraphicsEngine()->GetRenderStates().SetColorMask(true, true, true,
                                                                              true);
    nux::GraphicsEngine::GetInstance().GetGraphicsEngine()->GetRenderStates().SetBlend(false);

    m_FileEditTextBox->
}

void FileSelector::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{ m_FileEditTextBox->ProcessDraw(graphics_engine, force_draw); }

void FileSelector::RecvMouseEnter(int , int , unsigned long ,
                                  unsigned long )
{
}

void FileSelector::RecvMouseLeave(int , int , unsigned long ,
                                  unsigned long )
{
}

void FileSelector::RecvOpenButtonClick(int , int , unsigned long ,
                                       unsigned long )
{ sigClick.emit(); }

}
