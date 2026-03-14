#ifndef BASEWINDOW_H
#define BASEWINDOW_H

#include "../NuxCore/Math/Point.h"
#include "../NuxCore/ModernSignals.h"
#include "../NuxGraphics/Events.h"
#include "PaintLayer.h"
#include "View.h"
#include <memory>

namespace nux
{
class HLayout;
class PopUpWindow;

using ConfigureNotifyCallback = void (*)(int, int, Geometry &, void *);

class BaseWindow : public View
{

    public:
    BaseWindow(const char *WindowName = "");
    ~BaseWindow() override;

    nux::Property<bool> premultiply;

    Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                             NuxEventType event_type) override;
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    Layout *GetLayout() override;
    bool SetLayout(Layout *layout) override;

    void PushHigher(BaseWindow *floating_view);

    void PushLower(BaseWindow *floating_view);

    void PushToFront();

    void PushToBack();

    virtual void SetWindowSizeMatchLayout(bool b) { _size_match_layout = b; }

    [[nodiscard]] bool IsSizeMatchContent() const { return _size_match_layout; }

    virtual void ShowWindow(bool b, bool StartModal = false);
    void StopModal();
    [[nodiscard]] bool IsModal() const;
    [[nodiscard]] bool IsVisible() const;

    void SetGeometry(const Geometry &geo) override;

    void SetConfigureNotifyCallback(ConfigureNotifyCallback Callback, void *Data);

    void SetBackgroundLayer(AbstractPaintLayer *layer);
    void SetBackgroundColor(const RGB &color);

    void SetOpacity(float opacity);
    float GetOpacity();

    void EnableInputWindow(bool b, const char *title = "nux input window", bool take_focus = false,
                           bool override_redirect = false);
    bool InputWindowEnabled();

    void InputWindowEnableStruts(bool enable);
    bool InputWindowStrutsEnabled();

    void InputWindowEnableOverlayStruts(bool enable);
    bool InputWindowOverlayStrutsEnabled();

    void SetInputFocus();
    unsigned int GetInputWindowId();

    void SetEnterFocusInputArea(InputArea *input_area);

    void *GetBackupTextureData(int &width, int &height, int &format);

    nux::SimpleSignal<void(BaseWindow *)> sigVisible;

    nux::SimpleSignal<void(BaseWindow *)> sigHidden;

    std::string GetWindowName() { return _name; }

    void PresentInEmbeddedModeOnThisFrame(bool force = false);
    void MarkPresentedInEmbeddedMode();
    [[nodiscard]] bool AllowPresentationInEmbeddedMode() const;
    [[nodiscard]] nux::Geometry const &LastPresentedGeometryInEmbeddedMode() const;

    void PrepareParentRedirectedView();

    protected:
    void SetAcceptKeyNavFocus(bool accept);
    bool accept_key_nav_focus_;
    bool AcceptKeyNavFocus() override;

    ConfigureNotifyCallback m_configure_notify_callback;

    void *m_configure_notify_callback_data;

    Layout *m_layout;

    friend class ComboBox_Logic_WindowView;

    void PreLayoutManagement() override;
    long PostLayoutManagement(long LayoutResult) override;
    void ComputeContentPosition(float offsetX, float offsetY) override;

    virtual void LayoutWindowElements();

    virtual void NotifyConfigurationChange(int Width, int Height);

    [[nodiscard]] int GetBorder() const;
    [[nodiscard]] int GetTopBorder() const;
    void SetBorder(int border);
    void SetTopBorder(int border);
    int m_TopBorder;
    int m_Border;
    std::unique_ptr<AbstractPaintLayer> _paint_layer;

    bool _entering_visible_state;

    bool _entering_hidden_state;

    bool ChildNeedsRedraw();

    private:
    std::shared_ptr<IOpenGLBaseTexture> _background_texture;

    std::string _name;
    bool _size_match_layout;
    bool _is_visible;
    bool _is_modal;

    InputArea *_enter_focus_input_area;

    std::list<View *> m_InterfaceObject;

    bool _child_need_redraw;

    float _opacity{1.0f};

    bool _present_in_embedded_mode{false};

    nux::Geometry _last_presented_geometry_in_embedded_mode;

    bool _contents_ready_for_presentation{false};

    friend class PopUpWindow;
};

}

#endif
