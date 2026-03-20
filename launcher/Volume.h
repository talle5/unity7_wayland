
/*
 * Copyright (C) 2012 Canonical Ltd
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
 * Authored by: Andrea Azzarone <andrea.azzarone@canonical.com>
 */

#ifndef UNITYSHELL_VOLUME_H
#define UNITYSHELL_VOLUME_H

#include <memory>

#include <sigc++/trackable.h>
#include <string>


namespace unity::launcher
{

class Volume
{
    public:
    using Ptr = std::shared_ptr<Volume>;

    Volume() = default;
    virtual ~Volume() = default;

    [[nodiscard]] virtual bool CanBeEjected() const             = 0;
    [[nodiscard]] virtual bool CanBeFormatted() const           = 0;
    [[nodiscard]] virtual bool CanBeRemoved() const             = 0;
    [[nodiscard]] virtual bool CanBeStopped() const             = 0;
    [[nodiscard]] virtual std::string GetName() const           = 0;
    [[nodiscard]] virtual std::string GetIconName() const       = 0;
    [[nodiscard]] virtual std::string GetIdentifier() const     = 0;
    [[nodiscard]] virtual std::string GetUnixDevicePath() const = 0;
    [[nodiscard]] virtual std::string GetUri() const            = 0;
    [[nodiscard]] virtual bool HasSiblings() const              = 0;
    [[nodiscard]] virtual bool IsMounted() const                = 0;

    virtual void Eject()     = 0;
    virtual void Mount()     = 0;
    virtual void StopDrive() = 0;
    virtual void Unmount()   = 0;

    nux::SimpleSignal<void()> changed;
    nux::SimpleSignal<void()> removed;
    nux::SimpleSignal<void()> mounted;
    nux::SimpleSignal<void()> unmounted;
    nux::SimpleSignal<void()> ejected;
    nux::SimpleSignal<void()> stopped;

    private:
    Volume(Volume const &)            = delete;
    Volume &operator=(Volume const &) = delete;
};

}


#endif
