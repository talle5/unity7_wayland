

#include "Theme.h"

#include "ImageSurface.h"
#include "NuxCore.h"

#include "Rect.h"
#include <cstring>
#include <glib.h>
#include <string>

namespace nux
{

#define INT_TO_ENUM_ELEMENT(a) {a, #a}

using UXStyle = struct {
    UXStyleImageRef value;
    const char *style;
};

UXStyle UXStyleArray[] = {
    INT_TO_ENUM_ELEMENT(eIMAGE_STYLE_NONE),
    INT_TO_ENUM_ELEMENT(eSTROKE_CORNER_SQUARE),
    INT_TO_ENUM_ELEMENT(eSTROKE_CORNER_ROUND1),
    INT_TO_ENUM_ELEMENT(eSTROKE_CORNER_ROUND2),
    INT_TO_ENUM_ELEMENT(eSTROKE_CORNER_ROUND4),
    INT_TO_ENUM_ELEMENT(eSTROKE_CORNER_ROUND10),

    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND1),
    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND2),
    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND4),
    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND5),
    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND6),
    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND10),

    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND10_SHADOW),
    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_ROUND4_SHADOW),
    INT_TO_ENUM_ELEMENT(eSHAPE_CORNER_SHADOW),

    INT_TO_ENUM_ELEMENT(eTRIANGLE_UP),
    INT_TO_ENUM_ELEMENT(eTRIANGLE_DOWN),
    INT_TO_ENUM_ELEMENT(eTRIANGLE_LEFT),
    INT_TO_ENUM_ELEMENT(eTRIANGLE_RIGHT),

    INT_TO_ENUM_ELEMENT(eWINDOW_SIZEGRIP),

    INT_TO_ENUM_ELEMENT(eSHAPE_CHECK_MARK),
    INT_TO_ENUM_ELEMENT(eSHAPE_CHECK_BOX),

    INT_TO_ENUM_ELEMENT(eCHECKBOX_NORMAL_ON),
    INT_TO_ENUM_ELEMENT(eCHECKBOX_NORMAL_OFF),
    INT_TO_ENUM_ELEMENT(eCHECKBOX_FOCUS_ON),
    INT_TO_ENUM_ELEMENT(eCHECKBOX_FOCUS_OFF),
    INT_TO_ENUM_ELEMENT(eCHECKBOX_PRELIGHT_ON),
    INT_TO_ENUM_ELEMENT(eCHECKBOX_PRELIGHT_OFF),

    INT_TO_ENUM_ELEMENT(eRADIO_NORMAL_ON),
    INT_TO_ENUM_ELEMENT(eRADIO_NORMAL_OFF),
    INT_TO_ENUM_ELEMENT(eRADIO_FOCUS_ON),
    INT_TO_ENUM_ELEMENT(eRADIO_FOCUS_OFF),
    INT_TO_ENUM_ELEMENT(eRADIO_PRELIGHT_ON),
    INT_TO_ENUM_ELEMENT(eRADIO_PRELIGHT_OFF),

    INT_TO_ENUM_ELEMENT(eBUTTON_NORMAL),
    INT_TO_ENUM_ELEMENT(eBUTTON_FOCUS),
    INT_TO_ENUM_ELEMENT(eBUTTON_PRELIGHT),
    INT_TO_ENUM_ELEMENT(eSPINNERUP),
    INT_TO_ENUM_ELEMENT(eSPINNERDOWN),

    INT_TO_ENUM_ELEMENT(eCOMBOBOX_OPEN_BUTTON),
    INT_TO_ENUM_ELEMENT(eTAB_LEFT),
    INT_TO_ENUM_ELEMENT(eTAB_RIGHT),
    INT_TO_ENUM_ELEMENT(eSPINER_UP),
    INT_TO_ENUM_ELEMENT(eSPINER_DOWN),
    INT_TO_ENUM_ELEMENT(eTREE_NODE_OPEN),
    INT_TO_ENUM_ELEMENT(eTREE_NODE_CLOSE),

    INT_TO_ENUM_ELEMENT(eSCROLLBAR_TRIANGLE_UP),
    INT_TO_ENUM_ELEMENT(eSCROLLBAR_TRIANGLE_DOWN),
    INT_TO_ENUM_ELEMENT(eSCROLLBAR_TRIANGLE_LEFT),
    INT_TO_ENUM_ELEMENT(eSCROLLBAR_TRIANGLE_RIGHT),

    INT_TO_ENUM_ELEMENT(eVALUATORVERTICALMOVE),
    INT_TO_ENUM_ELEMENT(eVALUATORHORIZONTALMOVE),
    INT_TO_ENUM_ELEMENT(eVALUATORMOVE),

    INT_TO_ENUM_ELEMENT(eVECTORXLABEL),
    INT_TO_ENUM_ELEMENT(eVECTORYLABEL),
    INT_TO_ENUM_ELEMENT(eVECTORZLABEL),
    INT_TO_ENUM_ELEMENT(eVECTORWLABEL),

    INT_TO_ENUM_ELEMENT(eHSCROLLBAR),
    INT_TO_ENUM_ELEMENT(eVSCROLLBAR),

    INT_TO_ENUM_ELEMENT(eMATRIX3PREVIEW),
    INT_TO_ENUM_ELEMENT(eMATRIX4PREVIEW),
    INT_TO_ENUM_ELEMENT(eDOT6x6),

    INT_TO_ENUM_ELEMENT(eGraphIcon),
    INT_TO_ENUM_ELEMENT(eGraphBarIcon),

    INT_TO_ENUM_ELEMENT(eWindowCloseButton),

    {.value=eIMAGE_STYLE_NONE, .style=nullptr}
};

static UXStyleImageRef GetStyleImageRef(const char *style_name)
{
    int i = 0;

    while (UXStyleArray[i].style != nullptr) {
        if (strcmp(UXStyleArray[i].style, style_name) == 0) {
            return UXStyleArray[i].value;
        }

        i++;
    }

    return eIMAGE_STYLE_NONE;
}

UXTheme::UXTheme() { LoadPainterImages(); }

UXTheme::~UXTheme()
{
    std::list<PainterImage *>::iterator it;
    for (it = painter_image_list_.begin(); it != painter_image_list_.end(); it++) {
        if ((*it)->texture) {
            (*it)->texture->
        }
        delete (*it);
    }
    painter_image_list_.clear();
}

void UXTheme::ParseStartImage(GMarkupParseContext * , const gchar *element_name,
                              const gchar **attribute_names, const gchar **attribute_values,
                              gpointer user_data, GError ** )
{
    if (strcmp(element_name, "Image") != 0) {
        return;
    }

    const gchar **name_cursor  = attribute_names;
    const gchar **value_cursor = attribute_values;

    auto *theme       = static_cast<UXTheme *>(user_data);
    auto *pimage = new PainterImage;

    while (*name_cursor) {
        if (strcmp(*name_cursor, "style") == 0) {
            pimage->style = GetStyleImageRef(*value_cursor);
        }
        if (strcmp(*name_cursor, "border_left") == 0) {
            pimage->border_left = CharToInteger(*value_cursor);
        }
        if (strcmp(*name_cursor, "border_right") == 0) {
            pimage->border_right = CharToInteger(*value_cursor);
        }
        if (strcmp(*name_cursor, "border_top") == 0) {
            pimage->border_top = CharToInteger(*value_cursor);
        }
        if (strcmp(*name_cursor, "border_bottom") == 0) {
            pimage->border_bottom = CharToInteger(*value_cursor);
        }

        if (strcmp(*name_cursor, "Name") == 0) {
            IOpenGLBaseTexture *device_texture;

            std::string texture_filename = NUX_FIND_RESOURCE_LOCATION_NOFAIL(*value_cursor);
            device_texture               = theme->Load2DTextureFile(texture_filename.c_str());

            pimage->texture = device_texture;
        }

        name_cursor++;
        value_cursor++;
    }

    theme->painter_image_list_.push_back(pimage);
}

void UXTheme::ParseEndImage(GMarkupParseContext * , const gchar * ,
                            gpointer , GError ** )
{
}

void UXTheme::LoadPainterImages()
{
    std::string file_search      = "Painter.xml";
    std::string painter_filename = NUX_FIND_RESOURCE_LOCATION_NOFAIL(file_search.c_str());

    if (painter_filename == "") {
        nuxCriticalMsg("[GraphicsEngine::LoadPainterImages] Can't find Painter.xml file.");
        return;
    }


    GMarkupParser parser
        = {UXTheme::ParseStartImage, UXTheme::ParseEndImage, nullptr, nullptr, nullptr};

    GMarkupParseContext *context
        = g_markup_parse_context_new(&parser, G_MARKUP_TREAT_CDATA_AS_, this, nullptr);

    std::string str;
    LoadFileToString(str, painter_filename.c_str());

    if (g_markup_parse_context_parse(context, str.c_str(), str.length(), nullptr) == false) {
        nuxCriticalMsg("[GraphicsEngine::LoadPainterImages] Failed to parse data.");
        return;
    }
}

const PainterImage *UXTheme::GetImage(UXStyleImageRef style)
{
    std::list<PainterImage *>::iterator it;

    for (it = painter_image_list_.begin(); it != painter_image_list_.end(); it++) {
        if (!(*it)->texture) {
            IOpenGLBaseTexture *device_texture = Load2DTextureFile((*it)->filename.c_str());
            (*it)->texture              = device_texture;
        }

        if ((*it)->style == style) {
            return (*it);
        }
    }

    return nullptr;
}

Rect UXTheme::GetImageGeometry(UXStyleImageRef style)
{
    std::list<PainterImage *>::iterator it;

    for (it = painter_image_list_.begin(); it != painter_image_list_.end(); it++) {
        if (!(*it)->texture) {
            IOpenGLBaseTexture *device_texture = Load2DTextureFile((*it)->filename.c_str());
            (*it)->texture              = device_texture;
        }

        if ((*it)->style == style) {
            unsigned int width  = (*it)->texture->GetWidth();
            unsigned int height = (*it)->texture->GetHeight();
            return Rect(0, 0, width, height);
        }
    }

    nuxDebugMsg("[GraphicsEngine::GetImageGeometry] Cannot find UXStyleImageRef");
    return Rect(0, 0, 0, 0);
}

IOpenGLBaseTexture *UXTheme::Load2DTextureFile(const char *filename)
{
    IOpenGLBaseTexture *texture2D  = nux::GraphicsEngine::GetPtr().GetGpuDevice()->CreateSystemCapableTexture();
    NBitmapData *BitmapData = LoadImageFile(filename);

    if (BitmapData) {
        texture2D->Update(BitmapData);
        delete BitmapData;
    }
    return texture2D;
}

IOpenGLBaseTexture *UXTheme::Load2DTextureFileGenerateAlpha(const char * , int ,
                                                     int , int )
{ return nullptr; }
}
