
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
 */

#ifndef UNITYSHELL_SIMPLELAUNCHERICON_H
#define UNITYSHELL_SIMPLELAUNCHERICON_H

#include "LauncherIcon.h"
#include <string>
#include <unordered_map>


namespace unity
{
namespace launcher
{

class Launcher;

class SimpleLauncherIcon : public LauncherIcon
{

    public:
    SimpleLauncherIcon(IconType type)
          : LauncherIcon(type)
    {
        // Removidos os SetSetters e ligações ao GTK.
        // As propriedades modernas (icon_name, icon_pixbuf) agora guardam o valor sozinhas.
    }

    // O Nux antigo esperava uma textura aqui.
    // Para o nosso Unity moderno, retornamos nulo e o GraphicsEngine desenhará o ícone.
    nux::IOpenGLBaseTexture* GetTextureForSize(int size)
    {
        return nullptr;
    }

    void ReloadIcon()
    {
        // Vazio - O Wayland cuidará do refresh
    }

    // Properties
    nux::Property<std::string> icon_name;
    nux::Property<unity::glib::Object<GdkPixbuf> > icon_pixbuf;

    protected:
    std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);
};

}
}

#endif // SIMPLELAUNCHERICON_H
