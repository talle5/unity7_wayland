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

#ifndef ICONTEXTURESOURCE_H
#define ICONTEXTURESOURCE_H

//
#include "NuxCore/color/Color.h"
#include "NuxGraphics/IOpenGLTexture.h"
#include <vector>
#include "NuxCore/Math/Point.h"
#include "NuxCore/Math/Vector.h"

namespace unity::ui
{
    class IconTextureSource
    {
    public:
        enum TransformIndex
        {
            TRANSFORM_TILE = 0,
            TRANSFORM_IMAGE,
            TRANSFORM_HIT_AREA,
            TRANSFORM_GLOW,
            TRANSFORM_EMBLEM,
            TRANSFORM_SIZE
        };

        IconTextureSource();
        virtual ~IconTextureSource() {}

        std::vector<nux::Vec4<float>>& GetTransform(TransformIndex index, int monitor);

        [[nodiscard]] nux::Point3 const& LastRenderCenter(int monitor) const;
        [[nodiscard]] nux::Point3 const& LastLogicalCenter(int monitor) const;
        [[nodiscard]] nux::Vec3<float> const& LastRotation(int monitor) const;
        void RememberCenters(int monitor, nux::Point3 const& render, nux::Point3 const& logical);
        void RememberRotation(int monitor, nux::Vec3<float> const& rotation);

        void RememberSkip(int monitor, bool skip);
        [[nodiscard]] bool WasSkipping(int monitor) const;

        void RememberEmblem(int monitor, bool has_emblem);
        [[nodiscard]] bool HadEmblem(int monitor) const;

        void RememberCount(int monitor, unsigned count);
        [[nodiscard]] unsigned LastCount(int monitor) const;

        [[nodiscard]] virtual nux::RGBA BackgroundColor() const = 0;
        virtual nux::RGBA GlowColor() = 0;
        virtual nux::IOpenGLBaseTexture* TextureForSize(int size) = 0;

        [[nodiscard]] virtual unsigned Count() const;
        virtual nux::IOpenGLBaseTexture* CountTexture(double scale);
        [[nodiscard]] virtual nux::IOpenGLBaseTexture* Emblem() const;

    private:
        void ResetLastCount();

        std::vector<bool> skip_;
        std::vector<bool> had_emblem_;
        std::vector<unsigned> last_count_;
        std::vector<nux::Point3> last_render_center_;
        std::vector<nux::Point3> last_logical_center_;
        std::vector<nux::Vec3<float>> last_rotation_;
        std::vector<std::vector<std::vector<nux::Vec4<float>>>> transformations_;
    };
}

#endif // LAUNCHERICON_H
