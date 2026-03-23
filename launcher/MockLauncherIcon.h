
/*
 * Copyright (C) 2010 Canonical Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Authored by: Jason Smith <jason.smith@canonical.com>
 *
 */

#ifndef MOCKLAUNCHERICON_H
#define MOCKLAUNCHERICON_H

#include <bitset>

#include "../Nux/BaseWindow.h"
#include "../Nux/View.h"

#include <gtkmm-4.0/gtkmm.h>

#include "unity-shared/ApplicationManager.h"
#include "unity-shared/TimeUtil.h"

#include "LauncherIcon.h"
#include "MultiMonitor.h"

namespace unity::launcher
{
class MockApplicationWindow : public ApplicationWindow
{
    public:
    MockApplicationWindow(unsigned long xid) : xid_(xid)
    {
        title.SetGetterFunction([this] { return "MockApplicationWindow"; });
        icon.SetGetterFunction([this] { return ""; });
    }

    [[nodiscard]] virtual WindowType type() const { return WindowType::UNKNOWN; }

    [[nodiscard]] virtual unsigned long window_id() const { return xid_; }
    [[nodiscard]] virtual int monitor() const { return -1; }
    [[nodiscard]] virtual std::shared_ptr<Application> application() const
    { return std::shared_ptr<Application>(); }
    [[nodiscard]] virtual bool Focus() const { return false; }
    virtual void Quit() const {}

    private:
    unsigned long xid_;
};

class MockLauncherIcon : public LauncherIcon
{

    public:
    MockLauncherIcon(IconType type = IconType::APPLICATION)
        : type_(type), sort_priority_(DefaultPriority(type)), quirks_(monitors::MAX),
          quirk_progress_(monitors::MAX,
                          decltype(quirk_progress_)::value_type(unsigned(Quirk::LAST), 0.0f)),
          remote_uri_("fake")
    {
        tooltip_text = "Mock Icon";
        position     = Position::FLOATING;
    }

    [[nodiscard]] std::string GetName() const { return "MockLauncherIcon"; }

    void AddProperties(debug::IntrospectionData &introspection) {}

    void ShowTooltip() override { is_tooltip_visible_ = true; }
    void HideTooltip() override { is_tooltip_visible_ = false; }
    void PromptHideTooltip() override { is_tooltip_visible_ = false; }
    bool IsTooltipVisible() { return is_tooltip_visible_; }

    void SetShortcut(unsigned long shortcut) override {}

    unsigned long GetShortcut() override { return 0; }

    std::vector<std::shared_ptr<ApplicationWindow> > Windows()
    {
        std::vector<std::shared_ptr<ApplicationWindow> > result;

        result.push_back(std::make_shared<MockApplicationWindow>((100 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((500 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((200 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((100 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((600 << 16) + 200));

        return result;
    }

    std::vector<std::shared_ptr<ApplicationWindow> > WindowsOnViewport()
    {
        std::vector<std::shared_ptr<ApplicationWindow> > result;

        result.push_back(std::make_shared<MockApplicationWindow>((100 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((500 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((200 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((100 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((600 << 16) + 200));

        return result;
    }

    std::vector<std::shared_ptr<ApplicationWindow> > WindowsForMonitor(int monitor)
    {
        std::vector<std::shared_ptr<ApplicationWindow> > result;

        result.push_back(std::make_shared<MockApplicationWindow>((100 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((500 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((200 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((100 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((300 << 16) + 200));
        result.push_back(std::make_shared<MockApplicationWindow>((600 << 16) + 200));

        return result;
    }

    void SetSortPriority(int priority) override { sort_priority_ = priority; }

    void SetOrder(int order) override { order_ = order; }

    bool OpenQuicklist(bool select_first_item = false, int monitor = -1,
                       bool restore_input_focus = false) override
    { return false; }

    void CloseQuicklist() override {}

    void SetCenter(nux::Point3D<float> const &center, int monitor) override
    { center_[monitor] = center; }

    void ResetCenters(int monitor = -1) override
    {
        for (auto &pair : center_)
            pair.second.Set(0, 0, 0);
    }

    nux::Point3D<float> GetCenter(int monitor) override { return center_[monitor]; }

    nux::Point3D<float> GetSavedCenter(int monitor) override { return nux::Point3D<float>(); }

    void SaveCenter() override {}

    void Activate(ActionArg arg) override {}

    void OpenInstance(ActionArg arg) override {}

    int SortPriority() override { return sort_priority_; }

    int RelatedWindows() { return 7; }

    [[nodiscard]] bool WindowVisibleOnViewport() const override { return false; }

    [[nodiscard]] bool WindowVisibleOnMonitor(int monitor) const override { return false; }

    [[nodiscard]] size_t WindowsVisibleOnMonitor(int monitor) const override { return 0; }

    [[nodiscard]] size_t WindowsVisibleOnViewport() const override { return 0; }

    void SetVisibleOnMonitor(int monitor, bool visible) override {}

    [[nodiscard]] bool IsVisibleOnMonitor(int monitor) const override { return true; }

    float PresentUrgency() override { return 0.0f; }

    float GetProgress() override { return 0.0f; }

    bool ShowInSwitcher(bool current) override { return true; }

    [[nodiscard]] bool AllowDetailViewInSwitcher() const override { return true; }

    void InsertEntryRemote(LauncherEntryRemote::Ptr const &remote) override {}

    void RemoveEntryRemote(LauncherEntryRemote::Ptr const &remote) override {}

    unsigned long SwitcherPriority() override { return 0; }

    [[nodiscard]] bool GetQuirk(Quirk quirk, int monitor = -1) const override
    {
        if (monitor < 0) {
            for (unsigned i = 0; i < monitors::MAX; ++i) {
                if (!quirks_[i][unsigned(quirk)])
                    return false;
            }

            return true;
        }

        return quirks_[monitor][unsigned(quirk)];
    }

    void SetQuirk(Quirk quirk, bool value, int monitor = -1) override
    {
        if (monitor < 0) {
            for (unsigned i = 0; i < monitors::MAX; ++i) {
                quirks_[i][unsigned(quirk)]         = value;
                quirk_progress_[i][unsigned(quirk)] = value ? 1.0f : 0.0f;
            }
        } else {
            quirks_[monitor][unsigned(quirk)]         = value;
            quirk_progress_[monitor][unsigned(quirk)] = value ? 1.0f : 0.0f;
        }
    }

    void SkipQuirkAnimation(Quirk quirk, int monitor) override
    {
        float value = GetQuirk(quirk, monitor) ? 1.0f : 0.0f;

        if (monitor < 0) {
            for (unsigned i = 0; i < monitors::MAX; ++i)
                quirk_progress_[i][unsigned(quirk)] = value;
        } else {
            quirk_progress_[monitor][unsigned(quirk)] = value;
        }
    }

    [[nodiscard]] float GetQuirkProgress(Quirk quirk, int monitor) const override
    { return quirk_progress_[monitor][unsigned(quirk)]; }

    void SetQuirkDuration(Quirk quirk, unsigned duration, int monitor = -1) override {}

    [[nodiscard]] IconType GetIconType() const override { return type_; }

    [[nodiscard]] nux::RGBA BackgroundColor() const { return nux::RGBA(0xFFAAAAAA); }

    nux::RGBA GlowColor() { return nux::RGBA(0xFFAAAAAA); }

    [[nodiscard]] std::string RemoteUri() const override { return remote_uri_; }

    nux::IOpenGLBaseTexture *TextureForSize(int size)
    {
        if (icon_ && size == icon_->GetHeight())
            return icon_;

        if (icon_)
            icon_->UnReference();
        icon_ = nullptr;

        icon_ = TextureFromGtkTheme("firefox", size);
        return icon_;
    }

    MenuItemsVector Menus() { return MenuItemsVector(); }

    nux::DndAction QueryAcceptDrop(DndData const &dnd_data) { return nux::DNDACTION_NONE; }

    bool ShouldHighlightOnDrag(DndData const &dnd_data) { return false; }

    void AcceptDrop(DndData const &dnd_data) {}

    void SendDndEnter() override {}

    void SendDndLeave() override {}

    [[nodiscard]] std::string DesktopFile() const override { return std::string(""); }

    [[nodiscard]] bool IsSticky() const override { return false; }

    [[nodiscard]] bool IsVisible() const override { return false; }

    void AboutToRemove() override {}

    void Stick(bool save = true) override {}

    void UnStick() override {}

    void PerformScroll(ScrollDirection /*direction*/, unsigned long /*timestamp*/) override {}

    private:
    nux::IOpenGLBaseTexture *TextureFromGtkTheme(const char *icon_name, int size)
    {
        GdkPixbuf *pbuf;
        glib::Object<GtkIconInfo> info;
        nux::IOpenGLBaseTexture *result = nullptr;
        GError *error                   = NULL;
        GIcon *icon;

        GtkIconTheme *theme = gtk_icon_theme_get_default();

        icon = g_icon_new_for_string(icon_name, NULL);

        if (G_IS_ICON(icon)) {
            info = gtk_icon_theme_lookup_by_gicon(theme, icon, size, GTK_ICON_LOOKUP_FORCE_SIZE);
            g_object_unref(icon);
        } else {
            info = gtk_icon_theme_lookup_icon(theme, icon_name, size, GTK_ICON_LOOKUP_FORCE_SIZE);
        }

        if (!info)
            return nullptr;

        pbuf = gtk_icon_info_load_icon(info, &error);

        if (GDK_IS_PIXBUF(pbuf)) {
            result = nux::CreateTexture2DFromPixbuf(pbuf, true);
            g_object_unref(pbuf);
        } else {
            g_warning("Unable to load '%s' from icon theme: %s", icon_name,
                      error ? error->message : "unknown");
            g_error_free(error);
        }

        return result;
    }

    nux::IOpenGLBaseTexture *icon_{nullptr};
    IconType type_;
    int sort_priority_;
    int order_;
    std::vector<std::bitset<std::size_t(Quirk::LAST)> > quirks_;
    std::vector<std::vector<float> > quirk_progress_;
    std::map<int, nux::Point3D<float> > center_;
    std::string remote_uri_;
    bool is_tooltip_visible_{false};
};

}

#endif // MOCKLAUNCHERICON_H
