

#ifndef BASEOBJECT_H
#define BASEOBJECT_H

#include "../NuxCore/Math/Matrix4.h"
#include "../NuxCore/Rect.h"
#include "../NuxCore/Size.h"
#include "NuxCore/ModernSignals.h"
#include "NuxGraphics/Events.h"
#include <list>
#include <string>

namespace nux
{

class GraphicsEngine;

enum LayoutCompliance { eCompliantNone = 0, eCompliantWidth = 1 << 0, eCompliantHeight = 1 << 1 };

enum MinorDimensionPosition { MINOR_POSITION_CENTER, MINOR_POSITION_START, MINOR_POSITION_END };

using MinorDimensionSize = enum {
    MINOR_SIZE_FULL,
    MINOR_SIZE_PERCENTAGE,
    MINOR_SIZE_FIX,
    MINOR_SIZE_MATCHCONTENT,
};

using LayoutContentDistribution = enum {
    MAJOR_POSITION_CENTER,

    MAJOR_POSITION_START,

    MAJOR_POSITION_END,

    MAJOR_POSITION_SPREAD,

};

using SizeCompliance = enum {
    SIZE_EQUAL_WIDTH    = (1L),
    SIZE_EQUAL_HEIGHT   = (1L) << 1,
    SIZE_SMALLER_WIDTH  = (1L) << 2,
    SIZE_SMALLER_HEIGHT = (1L) << 3,
    SIZE_LARGER_WIDTH   = (1L) << 4,
    SIZE_LARGER_HEIGHT  = (1L) << 5,
    SIZE_FORCE_COMPLY   = (1L) << 6,
};

enum KeyNavDirection {
    KEY_NAV_NONE,
    KEY_NAV_UP,
    KEY_NAV_DOWN,
    KEY_NAV_RIGHT,
    KEY_NAV_LEFT,
    KEY_NAV_TAB_NEXT,
    KEY_NAV_TAB_PREVIOUS,
    KEY_NAV_ENTER,
};

class Layout;
class View;

class Area
{

    public:
    Area();
    virtual ~Area();

    int GetX() const;
    int GetY() const;
    int GetWidth() const;
    int GetHeight() const;

    void SetX(int x);
    void SetY(int y);
    void SetXY(int x, int y);
    void SetWidth(int w);
    void SetHeight(int h);

    int GetBaseX() const;
    int GetBaseY() const;
    int GetBaseWidth() const;
    int GetBaseHeight() const;
    void SetBaseX(int x);
    void SetBaseY(int y);
    void SetBaseXY(int x, int y);
    void SetBaseWidth(int w);
    void SetBaseHeight(int h);

    virtual void SetSize(int w, int h);
    virtual void SetBaseSize(int w, int h);

    virtual void SetMinimumSize(int w, int h);
    virtual void SetMaximumSize(int w, int h);
    virtual void SetMinMaxSize(int w, int h);

    virtual void SetMinimumWidth(int w);
    virtual void SetMaximumWidth(int w);
    virtual void SetMinimumHeight(int h);
    virtual void SetMaximumHeight(int h);

    virtual int GetMinimumWidth() const;
    virtual int GetMaximumWidth() const;
    virtual int GetMinimumHeight() const;
    virtual int GetMaximumHeight() const;

    virtual void ApplyMinWidth();
    virtual void ApplyMinHeight();
    virtual void ApplyMaxWidth();
    virtual void ApplyMaxHeight();

    virtual Size GetMinimumSize() const;
    virtual Size GetMaximumSize() const;

    Geometry const &GetGeometry() const;

    virtual void SetGeometry(int x, int y, int w, int h);

    void SetBaseString(std::string const &caption);
    std::string const &GetBaseString() const;

    virtual void SetGeometry(const Geometry &geo);

    Area *GetToplevel();

    Area *GetRootParent();

    Area *GetTopLevelViewWindow();

    bool HasTopLevelParent();

    bool IsChildOf(Area *parent);

    bool TestMousePointerInclusion(const Point2D<float> &mouse_position, NuxEventType event_type);

    bool TestMousePointerInclusionFilterMouseWheel(const Point2D<float> &mouse_position,
                                                   NuxEventType event);

    bool IsMousePointerInside() const;

    virtual long ComputeContentSize();
    virtual void ComputeContentPosition(float offsetX, float offsetY);

    virtual bool IsArea() const;
    virtual bool IsInputArea() const;
    virtual bool IsView() const;
    virtual bool IsLayout() const;
    virtual bool IsSpaceLayout() const;
    virtual bool IsViewWindow() const;

    Area *GetParentObject() const;

    void SetVisible(bool visible);

    bool IsVisible();

    void SetSensitive(bool);

    void SetInputEventSensitivity(bool sensitive);

    bool IsSensitive() const;

    bool GetInputEventSensitivity() const;

    nux::SimpleSignal<void(Area *)> ChildFocusChanged;

    nux::SimpleSignal<void(Area *, bool, KeyNavDirection)> key_nav_focus_change;

    nux::SimpleSignal<void(Area *)> key_nav_focus_activate;

    virtual unsigned int GetScaleFactor();

    virtual void SetScaleFactor(unsigned int sf);

    virtual MinorDimensionPosition GetPositioning();
    virtual void SetPositioning(MinorDimensionPosition p);

    virtual MinorDimensionSize GetExtend();
    virtual void SetExtend(MinorDimensionSize ext);

    virtual float GetPercentage();
    virtual void SetPercentage(float f);
    virtual bool IsLayoutDone();
    virtual void SetLayoutDone(bool b);

    void Set2DMatrix(const Matrix4 &mat);
    void Set2DTranslation(float tx, float ty, float tz);
    Matrix4 Get2DMatrix() const;

    Matrix4 Get3DMatrix() const;
    bool Is3DArea() const;

    virtual Geometry GetAbsoluteGeometry() const;

    int GetAbsoluteX() const;

    int GetAbsoluteY() const;

    int GetAbsoluteWidth() const;

    int GetAbsoluteHeight() const;

    virtual Geometry GetRootGeometry() const;

    int GetRootX() const;

    int GetRootY() const;

    int GetRootWidth() const;

    int GetRootHeight() const;

    nux::SimpleSignal<void(int, int, int, int)> OnResize;
    nux::SimpleSignal<void(Area *, bool)> OnVisibleChanged;
    nux::SimpleSignal<void(Area *, bool)> OnSensitiveChanged;

    nux::SimpleSignal<void(Area *, Geometry &)> geometry_changed;

    nux::SimpleSignal<void(Area *, int, int)> size_changed;

    nux::SimpleSignal<void(Area *, int, int)> position_changed;

    virtual bool SetParentObject(Area *parent);

    virtual void UnParentObject();

    virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                     NuxEventType event_type);

    virtual Area *FindKeyFocusArea(unsigned int key_symbol, unsigned long x11_key_code,
                                   unsigned long special_keys_state);

    void SetPathToKeyFocusArea();

    void ResetDownwardPathToKeyFocusArea();

    void ResetUpwardPathToKeyFocusArea();

    virtual bool InspectKeyEvent(unsigned int event_type, unsigned int keysym,
                                 const char *character);

    virtual Area *KeyNavIteration(KeyNavDirection direction);

    bool HasKeyFocus() const;

    void SetReconfigureParentLayoutOnGeometryChange(bool reconfigure_parent_layout);

    bool ReconfigureParentLayoutOnGeometryChange();

    void SetAcceptKeyboardEvent(bool accept_key_event);

    bool AcceptKeyboardEvent() const;

    void SetAcceptMouseWheelEvent(bool accept_mouse_wheel_event);

    bool AcceptMouseWheelEvent() const;

    protected:
    virtual void GeometryChangePending(bool, bool) {}

    virtual void GeometryChanged(bool, bool) {}

    virtual void RequestBottomUpLayoutComputation(Area *bo_initiator);

    void InnerGetAbsoluteGeometry(Geometry &geometry);

    void InnerGetRootGeometry(Geometry &geometry);

    bool on_geometry_change_reconfigure_parent_layout_;

    bool has_key_focus_;

    void SetNextObjectToKeyFocusArea(Area *);

    Area *GetNextObjectToKeyFocusArea();

    Area *next_object_to_key_focus_area_;

    public:
    virtual void SetRedirectRenderingToTexture(bool redirect);

    virtual bool RedirectRenderingToTexture() const;

    void SetPresentRedirectedView(bool present_redirected_view);

    bool PresentRedirectedView() const;
    const std::list<Area *> &GetChildren() const;
    void AddChild(Area *child);

    protected:
    bool redirect_rendering_to_texture_;
    bool update_backup_texture_;
    bool present_redirected_view_;

    virtual void SetUpdateBackupTextureForChildRendering(bool update);
    virtual bool UpdateBackupTextureForChildRendering() const;

    private:
    void ReconfigureParentLayout(Area *child = 0);
    void CheckMinSize();
    void CheckMaxSize();

    Geometry geometry_;

    Area *parent_area_;

    bool visible_;
    bool sensitive_;
    bool view_enabled_;

    std::string base_string_;

    Size min_size_;
    Size max_size_;

    unsigned int scale_factor_;
    MinorDimensionPosition minor_axis_position_;
    MinorDimensionSize minor_axis_size_;
    float minor_axis_size_scale_;
    bool layout_done_;

    Matrix4 _2d_xform;

    Matrix4 _3d_xform;

    bool _3d_area;

    std::list<Area *> _children_list;

    bool accept_mouse_wheel_event_;
    bool accept_keyboard_event_;

    friend class Layout;
    friend class View;
};
}
#endif
