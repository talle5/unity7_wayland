#include "Area.h"
#include "../NuxCore/Math/Point.h"
#include "../NuxCore/NuxCore.h"
#include "../NuxGraphics/Events.h"
#include "../NuxGraphics/GraphicsEngine.h"
#include "BaseWindow.h"
#include "InputArea.h"
#include "Layout.h"
#include "WidgetMetrics.h"
#include <string>

namespace nux
{
// const int DEFAULT_WIDGET_WIDTH  = 100;
// const int DEFAULT_WIDGET_HEIGHT = 100;
// const int AREA_MIN_WIDTH        = 1;
// const int AREA_MIN_HEIGHT       = 1;
// const int AREA_MAX_WIDTH        = 9999;
// const int AREA_MAX_HEIGHT       = 9999;

Area::Area()
    : redirect_rendering_to_texture_(false), update_backup_texture_(false),
      present_redirected_view_(false),
      geometry_(0, 0, DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT),
      min_size_(AREA_MIN_WIDTH, AREA_MIN_HEIGHT), max_size_(AREA_MAX_WIDTH, AREA_MAX_HEIGHT),
      minor_axis_position_(), minor_axis_size_(), minor_axis_size_scale_(0), layout_done_(false)

{
    visible_      = true;
    view_enabled_ = true;
    parent_area_  = nullptr;

    next_object_to_key_focus_area_ = nullptr;
    has_key_focus_                 = false;

    scale_factor_ = 1;
    sensitive_    = true;

    on_geometry_change_reconfigure_parent_layout_ = true;
    accept_mouse_wheel_event_                     = false;
    accept_keyboard_event_                        = false;

    _2d_xform.Identity();
    _3d_xform.Identity();
    _3d_area = false;
}

Area::~Area()
{
    ResetDownwardPathToKeyFocusArea();
    ResetUpwardPathToKeyFocusArea();
}

std::string const &Area::GetBaseString() const { return base_string_; }

void Area::SetBaseString(std::string const &caption) { base_string_ = caption; }

void Area::CheckMinSize()
{
    int w = min_size_.width;
    w     = Max<int>(AREA_MIN_WIDTH, w);
    int h = min_size_.height;
    h     = Max<int>(AREA_MIN_HEIGHT, h);

    min_size_ = Size(w, h);

    if (min_size_.width > max_size_.width) {
        max_size_.width = min_size_.width;
    }

    if (min_size_.height > max_size_.height) {
        max_size_.height = min_size_.height;
    }

    if (geometry_.width < min_size_.width) {
        geometry_.width = min_size_.width;
    }

    if (geometry_.height < min_size_.height) {
        geometry_.height = min_size_.height;
    }
}

void Area::CheckMaxSize()
{
    int w = max_size_.width;
    w     = w <= AREA_MAX_WIDTH ? w : AREA_MAX_WIDTH;
    int h = max_size_.height;
    h     = h <= AREA_MAX_HEIGHT ? h : AREA_MAX_HEIGHT;

    max_size_ = Size(w, h);

    if (min_size_.width > max_size_.width) {
        min_size_.width = max_size_.width;
    }

    if (min_size_.height > max_size_.height) {
        min_size_.height = max_size_.height;
    }

    if (geometry_.width > max_size_.width) {
        geometry_.width = max_size_.width;
    }

    if (geometry_.height > max_size_.height) {
        geometry_.height = max_size_.height;
    }
}

void Area::SetMinimumSize(int w, int h)
{
    nuxAssert(w >= 0);
    nuxAssert(h >= 0);
    min_size_ = Size(w, h);

    CheckMinSize();

    ReconfigureParentLayout();
}

void Area::SetMaximumSize(int w, int h)
{
    nuxAssert(w >= 0);
    nuxAssert(h >= 0);
    max_size_ = Size(w, h);

    CheckMaxSize();

    ReconfigureParentLayout();
}

void Area::SetMinMaxSize(int w, int h)
{
    nuxAssert(w >= 0);
    nuxAssert(h >= 0);
    SetMinimumSize(w, h);
    SetMaximumSize(w, h);
}

void Area::ApplyMinWidth()
{
    geometry_.width = min_size_.width;

    ReconfigureParentLayout();
}

void Area::ApplyMinHeight()
{
    geometry_.height = min_size_.height;

    ReconfigureParentLayout();
}

void Area::ApplyMaxWidth()
{
    geometry_.width = max_size_.width;

    ReconfigureParentLayout();
}

void Area::ApplyMaxHeight()
{
    geometry_.height = max_size_.height;

    ReconfigureParentLayout();
}

Size Area::GetMinimumSize() const { return min_size_; }

Size Area::GetMaximumSize() const { return max_size_; }

void Area::SetMinimumWidth(int w)
{
    nuxAssert(w >= 0);
    min_size_.width = w;
    CheckMinSize();
    ReconfigureParentLayout();
}

void Area::SetMaximumWidth(int w)
{
    nuxAssert(w >= 0);
    max_size_.width = w;
    CheckMaxSize();
    ReconfigureParentLayout();
}

void Area::SetMinimumHeight(int h)
{
    nuxAssert(h >= 0);
    min_size_.height = h;
    CheckMinSize();
    ReconfigureParentLayout();
}

void Area::SetMaximumHeight(int h)
{
    nuxAssert(h >= 0);
    max_size_.height = h;
    CheckMaxSize();
    ReconfigureParentLayout();
}

int Area::GetMinimumWidth() const { return min_size_.width; }

int Area::GetMaximumWidth() const { return max_size_.width; }

int Area::GetMinimumHeight() const { return min_size_.height; }

int Area::GetMaximumHeight() const { return max_size_.height; }

unsigned int Area::GetScaleFactor() { return scale_factor_; }

void Area::SetScaleFactor(unsigned int sf) { scale_factor_ = sf; }

bool Area::SetParentObject(Area *parent)
{
    if (parent == nullptr) {
        nuxAssertMsg(0, "[Area::SetParentObject] Invalid parent obejct.");
        return false;
    }

    if (parent_area_ && (parent_area_ != parent)) {
        nuxAssertMsg(false, "[Area::SetParentObject] Object already has a parent. You "
                            "must UnParent the object before you can parenting again.");
        return false;
    }

    if (parent_area_) {

        return true;
    }

    parent_area_ = parent;

    return true;
}

void Area::UnParentObject()
{

    if (has_key_focus_ || next_object_to_key_focus_area_) {}

    if (parent_area_) {
        parent_area_ = nullptr;
    }
}

Area *Area::GetParentObject() const { return parent_area_; }

int Area::GetX() const { return geometry_.x; }

int Area::GetBaseX() const { return GetX(); }

int Area::GetY() const { return geometry_.y; }

int Area::GetBaseY() const { return GetY(); }

int Area::GetWidth() const { return geometry_.width; }

int Area::GetBaseWidth() const { return GetWidth(); }

int Area::GetHeight() const { return geometry_.height; }

int Area::GetBaseHeight() const { return GetHeight(); }

void Area::SetGeometry(int x, int y, int w, int h)
{
    h = nux::Clamp<int>(h, min_size_.height, max_size_.height);
    w = nux::Clamp<int>(w, min_size_.width, max_size_.width);

    bool detected_size_change     = false;
    bool detected_position_change = false;

    if (geometry_.x != x || geometry_.y != y)
        detected_position_change = true;

    if (geometry_.width != w || geometry_.height != h)
        detected_size_change = true;

    if (!detected_position_change && !detected_size_change)
        return;

    GeometryChangePending(detected_position_change, detected_size_change);
    geometry_.Set(x, y, w, h);
    ReconfigureParentLayout();
    GeometryChanged(detected_position_change, detected_size_change);

    geometry_changed.emit(this, geometry_);

    if (detected_position_change)
        position_changed.emit(this, x, y);

    if (detected_size_change)
        size_changed.emit(this, w, h);
}

void Area::SetGeometry(const Geometry &geo) { SetGeometry(geo.x, geo.y, geo.width, geo.height); }

Geometry const &Area::GetGeometry() const { return geometry_; }

void Area::SetX(int x) { SetGeometry(x, geometry_.y, geometry_.width, geometry_.height); }

void Area::SetY(int y) { SetGeometry(geometry_.x, y, geometry_.width, geometry_.height); }

void Area::SetBaseX(int x) { SetX(x); }

void Area::SetBaseY(int y) { SetY(y); }

void Area::SetXY(int x, int y) { SetGeometry(x, y, geometry_.width, geometry_.height); }

void Area::SetBaseXY(int x, int y) { SetXY(x, y); }

void Area::SetSize(int w, int h) { SetGeometry(geometry_.x, geometry_.y, w, h); }

void Area::SetBaseSize(int w, int h) { SetSize(w, h); }

void Area::SetWidth(int w) { SetGeometry(geometry_.x, geometry_.y, w, geometry_.height); }

void Area::SetBaseWidth(int w) { SetWidth(w); }

void Area::SetHeight(int h) { SetGeometry(geometry_.x, geometry_.y, geometry_.width, h); }

void Area::SetBaseHeight(int h) { SetHeight(h); }

long Area::ComputeContentSize() { return (eCompliantWidth | eCompliantHeight); }

void Area::ComputeContentPosition(float, float) {}

void Area::SetReconfigureParentLayoutOnGeometryChange(bool reconfigure_parent_layout)
{ on_geometry_change_reconfigure_parent_layout_ = reconfigure_parent_layout; }

bool Area::ReconfigureParentLayoutOnGeometryChange()
{ return on_geometry_change_reconfigure_parent_layout_; }

void Area::ReconfigureParentLayout(Area *area)
{ nux::GraphicsEngine::GetPtr().ComputeLayoutNow(this); }

void Area::RequestBottomUpLayoutComputation(Area *bo_initiator)
{
    if (parent_area_ && parent_area_->IsLayout()) {
        parent_area_->RequestBottomUpLayoutComputation(bo_initiator);
    }
}

void Area::SetVisible(bool visible)
{
    if (IsLayout())
        return;

    if (visible_ == visible)
        return;

    visible_ = visible;

    OnVisibleChanged.emit(this, visible_);
}

bool Area::IsVisible() { return visible_; }

void Area::SetSensitive(bool sensitive) { SetInputEventSensitivity(sensitive); }

void Area::SetInputEventSensitivity(bool sensitive)
{
    if (IsLayout())
        return;

    if (sensitive_ == sensitive)
        return;

    sensitive_ = sensitive;

    OnSensitiveChanged.emit(this, sensitive_);
}

bool Area::IsSensitive() const { return GetInputEventSensitivity(); }

bool Area::GetInputEventSensitivity() const { return sensitive_; }

MinorDimensionPosition Area::GetPositioning() { return minor_axis_position_; }

void Area::SetPositioning(MinorDimensionPosition p) { minor_axis_position_ = p; }

MinorDimensionSize Area::GetExtend() { return minor_axis_size_; }

void Area::SetExtend(MinorDimensionSize ext) { minor_axis_size_ = ext; }

float Area::GetPercentage() { return minor_axis_size_scale_; }

void Area::SetPercentage(float p) { minor_axis_size_scale_ = p; }

bool Area::IsLayoutDone() { return layout_done_; }

void Area::SetLayoutDone(bool b) { layout_done_ = b; }

bool Area::IsArea() const { return true; }

bool Area::IsInputArea() const { return dynamic_cast<const InputArea *>(this) != nullptr; }

void Area::Set2DMatrix(const Matrix4 &mat) { _2d_xform = mat; }

void Area::Set2DTranslation(float tx, float ty, float tz) { _2d_xform.Translate(tx, ty, tz); }

Matrix4 Area::Get2DMatrix() const { return _2d_xform; }

Matrix4 Area::Get3DMatrix() const { return _3d_xform; }

bool Area::Is3DArea() const { return _3d_area; }

static void MatrixXFormGeometry(const Matrix4 &matrix, Geometry &geo)
{
    Vec4<float> in(geo.x, geo.y, 0, 1);
    Vec4<float> out = matrix * in;
    geo.x           = out.x;
    geo.y           = out.y;
}

bool Area::IsView() const { return dynamic_cast<const View *>(this) != nullptr; }
bool Area::IsLayout() const { return dynamic_cast<const Layout *>(this) != nullptr; }
bool Area::IsViewWindow() const { return dynamic_cast<const BaseWindow *>(this) != nullptr; }
bool Area::IsSpaceLayout() const { return false; } // Ignoramos o SpaceLayout legado

void Area::InnerGetAbsoluteGeometry(Geometry &geo)
{
    // Removida a verificação do window_thread_
    if (dynamic_cast<const BaseWindow *>(this) != nullptr) {
        geo.x = GetBaseX();
        geo.y = GetBaseY();
    } else if (parent_area_) {
        parent_area_->InnerGetAbsoluteGeometry(geo);
        geo.x += GetBaseX();
        geo.y += GetBaseY();
    }
}

Geometry Area::GetAbsoluteGeometry() const
{
    nux::Geometry geo = geometry_;
    MatrixXFormGeometry(_2d_xform, geo);

    Area *parent = GetParentObject();
    if (parent)
        parent->InnerGetAbsoluteGeometry(geo);

    return geo;
}

int Area::GetAbsoluteX() const { return GetAbsoluteGeometry().x; }

int Area::GetAbsoluteY() const { return GetAbsoluteGeometry().y; }

int Area::GetAbsoluteWidth() const { return GetAbsoluteGeometry().width; }

int Area::GetAbsoluteHeight() const { return GetAbsoluteGeometry().height; }

void Area::InnerGetRootGeometry(Geometry &geometry)
{

    MatrixXFormGeometry(_2d_xform, geometry);

    Area *parent = GetParentObject();
    if (parent)
        parent->InnerGetRootGeometry(geometry);
}

Geometry Area::GetRootGeometry() const
{
    nux::Geometry geo = geometry_;
    MatrixXFormGeometry(_2d_xform, geo);

    Area *parent = GetParentObject();
    if (parent)
        parent->InnerGetRootGeometry(geo);

    return geo;
}

int Area::GetRootX() const { return GetRootGeometry().x; }

int Area::GetRootY() const { return GetRootGeometry().y; }

int Area::GetRootWidth() const { return GetRootGeometry().width; }

int Area::GetRootHeight() const { return GetRootGeometry().height; }

Area *Area::GetToplevel() { return GetRootParent(); }

Area *Area::GetRootParent()
{

    Area *parent = GetParentObject();
    if (!parent) {
        return nullptr;
    }
    return parent->GetRootParent();
}

Area *Area::GetTopLevelViewWindow()
{
    Area *area = GetRootParent();

    if (area && area->IsViewWindow())
        return area;

    return nullptr;
}

bool Area::HasTopLevelParent()
{
    if (GetRootParent()) {
        return true;
    }
    return false;
}

bool Area::IsChildOf(Area *parent)
{
    if (this == parent)
        return true;

    if (!parent || !parent_area_)
        return false;

    return parent_area_->IsChildOf(parent);
}

void Area::SetAcceptKeyboardEvent(bool accept_keyboard_event)
{ accept_keyboard_event_ = accept_keyboard_event; }

bool Area::AcceptKeyboardEvent() const { return accept_keyboard_event_; }

void Area::SetAcceptMouseWheelEvent(bool accept_mouse_wheel_event)
{ accept_mouse_wheel_event_ = accept_mouse_wheel_event; }

bool Area::AcceptMouseWheelEvent() const { return accept_mouse_wheel_event_; }

bool Area::TestMousePointerInclusion(const Point2D<float> &mouse_position, NuxEventType event_type)
{
    if ((IsLayout() == false)
        && ((visible_ == false) || (sensitive_ == false) || (view_enabled_ == false))) {

        return false;
    }

    bool mouse_pointer_inside_area = false;
    {
        mouse_pointer_inside_area = GetAbsoluteGeometry().IsInside(mouse_position);
    }

    if ((event_type == NUX_MOUSE_WHEEL) && mouse_pointer_inside_area) {
        if (accept_mouse_wheel_event_ == false)
            return false;
    }

    return mouse_pointer_inside_area;
}

bool Area::TestMousePointerInclusionFilterMouseWheel(const Point2D<float> &mouse_position,
                                                     NuxEventType)
{
    if ((IsLayout() == false)
        && ((visible_ == false) || (sensitive_ == false) || (view_enabled_ == false))) {

        return false;
    }

    bool mouse_pointer_inside_area = false;
    {
        mouse_pointer_inside_area = GetAbsoluteGeometry().IsInside(mouse_position);
    }

    return mouse_pointer_inside_area;
}

Area *Area::FindAreaUnderMouse(const Point2D<float> &, NuxEventType) { return nullptr; }

Area *Area::FindKeyFocusArea(unsigned int key_symbol, unsigned long x11_key_code,
                             unsigned long special_keys_state)
{
    if (has_key_focus_) {
        return this;
    } else if (next_object_to_key_focus_area_) {
        return next_object_to_key_focus_area_->FindKeyFocusArea(key_symbol, x11_key_code,
                                                                special_keys_state);
    }
    return nullptr;
}

void Area::SetNextObjectToKeyFocusArea(Area *area) { next_object_to_key_focus_area_ = area; }

Area *Area::GetNextObjectToKeyFocusArea() { return next_object_to_key_focus_area_; }

void Area::SetPathToKeyFocusArea()
{
    has_key_focus_                 = true;
    next_object_to_key_focus_area_ = nullptr;

    Area *child  = this;
    Area *parent = GetParentObject();

    while (parent) {
        parent->next_object_to_key_focus_area_                                     = child;
        parent_area_->next_object_to_key_focus_area_->parent_area_->has_key_focus_ = false;
        child                                                                      = parent;
        parent = parent->GetParentObject();
    }
}

void Area::ResetDownwardPathToKeyFocusArea()
{
    has_key_focus_ = false;
    if (next_object_to_key_focus_area_) {
        next_object_to_key_focus_area_->ResetDownwardPathToKeyFocusArea();
    }
    if (next_object_to_key_focus_area_)
        next_object_to_key_focus_area_->

            next_object_to_key_focus_area_ = nullptr;
}

void Area::ResetUpwardPathToKeyFocusArea()
{
    has_key_focus_ = false;
    if (parent_area_) {
        parent_area_->ResetUpwardPathToKeyFocusArea();
    }
    if (next_object_to_key_focus_area_)
        next_object_to_key_focus_area_->

            next_object_to_key_focus_area_ = nullptr;
}

bool Area::InspectKeyEvent(unsigned int, unsigned int, const char *) { return false; }

Area *Area::KeyNavIteration(KeyNavDirection) { return nullptr; }

bool Area::HasKeyFocus() const { return has_key_focus_; }

bool Area::IsMousePointerInside() const
{
    Geometry geo = GetAbsoluteGeometry();
    // Agora pegamos a posição que o GTK informou ao nosso motor unificado
    Point2D<float> position = nux::GraphicsEngine::GetPtr().GetMousePosition();

    return geo.IsInside(position);
}

bool Area::RedirectRenderingToTexture() const { return redirect_rendering_to_texture_; }

void Area::SetUpdateBackupTextureForChildRendering(bool update)
{ update_backup_texture_ = update; }

bool Area::UpdateBackupTextureForChildRendering() const { return update_backup_texture_; }

void Area::SetRedirectRenderingToTexture(bool b) { redirect_rendering_to_texture_ = b; }

void Area::SetPresentRedirectedView(bool present_redirected_view)
{ present_redirected_view_ = present_redirected_view; }

bool Area::PresentRedirectedView() const { return present_redirected_view_; }

const std::list<Area *> &Area::GetChildren() const { return _children_list; }

void Area::AddChild(Area *child)
{
    if (child)
        _children_list.push_back(child);
    child->parent_area_ = this;
}

}