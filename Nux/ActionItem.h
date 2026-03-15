

#ifndef ACTIONITEM_H
#define ACTIONITEM_H

#include "NuxGraphics/GraphicsEngine.h"

namespace nux
{

class MenuBar;
class MenuPage;

class ActionItem
{
    public:
    ActionItem(const char *label = nullptr, int UserValue = 0);
    ~ActionItem();

    void Activate(bool b);
    void Trigger() const;

    void DrawAsMenuItem(GraphicsEngine &GfxContext, InputArea &area, bool is_highlighted,
                        bool draw_icone);
    void DrawAsToolButton(GraphicsEngine &GfxContext, InputArea &area);
    void Enable(bool b);
    bool isEnabled() const;

    void SetLabel(const char *label);
    const char *GetLabel() const;
    int GetUserValue() const {
        return m_UserValue; }




    void SetFont(std::shared_ptr<FontTexture> font);
    void SetIcon(const IOpenGLBaseTexture *icon);
    const IOpenGLBaseTexture *GetIcon();

    nux::SimpleSignal<void()> sigAction;

    private:

    int m_UserValue;
    IOpenGLBaseTexture *m_Icon;
    std::string m_Label;
    bool m_IsActivated;
    MenuPage *m_Menu;
    bool m_Enable;

    friend class MenuBar;
    friend class MenuPage;
};

}

#endif
