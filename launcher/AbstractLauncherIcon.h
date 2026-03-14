/*
 * Copyright (C) 2011 Canonical Ltd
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

#ifndef ABSTRACTLAUNCHERICON_H
#define ABSTRACTLAUNCHERICON_H

#include "../NuxCore/ModernSignals.h"
#include "LauncherEntryRemote.h"
#include "Nux/View.h"
#include "unity-shared/IconTextureSource.h"
#include "unity-shared/Introspectable.h"
#include <unity-shared/ApplicationManager.h>
#include <vector>

namespace unity::launcher
{
    struct ActionArg
    {
        enum class Source
        {
            LAUNCHER,
            LAUNCHER_KEYBINDING,
            SWITCHER,
            OTHER,
        };

        ActionArg() : source(Source::OTHER), button(0), timestamp(0), target(0), monitor(-1)
        {
        }

        ActionArg(Source source, int button, unsigned long timestamp = 0, unsigned long target = 0,
                  int monitor = -1)
            : source(source), button(button), timestamp(timestamp), target(target), monitor(monitor)
        {
        }

        Source source;
        int button;
        unsigned long timestamp;
        unsigned long target;
        int monitor;
    };

    struct DbusmenuMenuitem
    {
    };

    class AbstractLauncherIcon : public ui::IconTextureSource, public debug::Introspectable
    {
    public:
        using Ptr = std::shared_ptr<AbstractLauncherIcon>;
        using MenuItemsVector = std::vector<unity::glib::Object<DbusmenuMenuitem>>;
        using TransformVector = std::vector<nux::Vec4<float>>;

        enum class IconType
        {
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

        enum class Quirk
        {
            VISIBLE = 0,
            ACTIVE,
            RUNNING,
            URGENT,
            PRESENTED,
            UNFOLDED,
            STARTING,
            SHIMMER,
            DESAT,
            GLOW,
            PROGRESS,
            PULSE_ONCE,
            CENTER_SAVED,

            LAST
        };

        enum class Position { BEGIN, FLOATING, END };

        enum class ScrollDirection { UP, DOWN };

        ~AbstractLauncherIcon() override = default;

        inline static nux::Property<unsigned> icon_size = 48;
        inline static nux::Property<bool> scroll_inactive_icons = true;
        inline static nux::Property<bool> minimize_window_on_click = false;
        nux::Property<std::string> tooltip_text;
        nux::Property<bool> tooltip_enabled;
        nux::Property<Position> position;
        nux::Property<bool> removed;

        virtual void ShowTooltip() = 0;
        virtual void HideTooltip() = 0;
        virtual void PromptHideTooltip() = 0;

        virtual void SetShortcut(unsigned long shortcut) = 0;

        virtual unsigned long GetShortcut() = 0;

        virtual void SetSortPriority(int priority) = 0;

        virtual bool OpenQuicklist(bool select_first_item = false, int monitor = -1,
                                   bool restore_input_focus = false) = 0;
        virtual void CloseQuicklist() = 0;

        virtual void SetCenter(nux::Point3 const& center, int monitor) = 0;

        virtual void ResetCenters(int monitor = -1) = 0;

        virtual nux::Point3 GetCenter(int monitor) = 0;

        virtual nux::Point3 GetSavedCenter(int monitor) = 0;

        virtual void SaveCenter() = 0;

        virtual void Activate(ActionArg arg) = 0;

        virtual void OpenInstance(ActionArg arg) = 0;

        virtual int SortPriority() = 0;

        virtual void SetOrder(int order) = 0;

        virtual WindowList Windows() = 0;

        virtual WindowList WindowsForMonitor(int monitor) = 0;

        virtual WindowList WindowsOnViewport() = 0;

        [[nodiscard]] virtual bool WindowVisibleOnMonitor(int monitor) const = 0;

        [[nodiscard]] virtual bool WindowVisibleOnViewport() const = 0;

        [[nodiscard]] virtual size_t WindowsVisibleOnMonitor(int monitor) const = 0;

        [[nodiscard]] virtual size_t WindowsVisibleOnViewport() const = 0;

        virtual float PresentUrgency() = 0;

        virtual float GetProgress() = 0;

        virtual bool ShowInSwitcher(bool current) = 0;
        [[nodiscard]] virtual bool AllowDetailViewInSwitcher() const = 0;

        virtual uint64_t SwitcherPriority() = 0;

        [[nodiscard]] virtual bool GetQuirk(Quirk quirk, int monitor = -1) const = 0;

        virtual void SetQuirk(Quirk quirk, bool value, int monitor = -1) = 0;

        [[nodiscard]] virtual float GetQuirkProgress(Quirk quirk, int monitor) const = 0;

        virtual void SetQuirkDuration(Quirk quirk, unsigned duration, int monitor = -1) = 0;

        virtual void SkipQuirkAnimation(Quirk quirk, int monitor = -1) = 0;

        [[nodiscard]] virtual IconType GetIconType() const = 0;

        [[nodiscard]] virtual std::string RemoteUri() const = 0;

        virtual void SendDndEnter() = 0;

        virtual void SendDndLeave() = 0;

        virtual void InsertEntryRemote(LauncherEntryRemote::Ptr const& remote) = 0;
        virtual void RemoveEntryRemote(LauncherEntryRemote::Ptr const& remote) = 0;

        [[nodiscard]] virtual std::string DesktopFile() const = 0;

        [[nodiscard]] virtual bool IsSticky() const = 0;

        [[nodiscard]] virtual bool IsVisible() const = 0;

        [[nodiscard]] virtual bool IsVisibleOnMonitor(int monitor) const = 0;

        virtual void SetVisibleOnMonitor(int monitor, bool visible) = 0;

        virtual void AboutToRemove() = 0;

        virtual void Stick(bool save = true) = 0;

        virtual void UnStick() = 0;

        static int DefaultPriority(IconType type) { return static_cast<int>(type) * 1000; }

        virtual void PerformScroll(ScrollDirection direction, unsigned long timestamp) = 0;

        nux::SimpleSignal<void(int (int (unsigned long)))> mouse_down;
        nux::SimpleSignal<void(int (int (unsigned long)))> mouse_up;
        nux::SimpleSignal<void(int (int (unsigned long)))> mouse_click;
        nux::SimpleSignal<void(int)> mouse_enter;
        nux::SimpleSignal<void(int)> mouse_leave;

        nux::SimpleSignal<void(Ptr const&(int))> needs_redraw;
        nux::SimpleSignal<void(Ptr const&)> remove;
        nux::SimpleSignal<void(nux::View&)> tooltip_visible;
        nux::SimpleSignal<void(int)> visibility_changed;
        nux::SimpleSignal<void(int)> windows_changed;
        nux::SimpleSignal<void(Quirk (int))> quirks_changed;
        nux::SimpleSignal<void()> position_saved;
        nux::SimpleSignal<void()> position_forgot;
        nux::SimpleSignal<void(std::string const&)> uri_changed;
    };
}

#endif // ABSTRACTLAUNCHERICON_H
