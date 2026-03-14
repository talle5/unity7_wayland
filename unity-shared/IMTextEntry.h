
/*
 * Copyright (C) 2011-2012 Canonical Ltd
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
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 *              Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef IM_TEXT_ENTRY_H
#define IM_TEXT_ENTRY_H


#include "../Nux/TextEntry.h"

namespace unity
{

class IMTextEntry : public nux::TextEntry
{
  
public:
  IMTextEntry();

  nux::Property<bool> clipboard_enabled;

  bool im_preedit();

protected:
  virtual void InsertText(std::string const& text);
  void CopyClipboard() override;
  void PasteClipboard() override;
  void PastePrimaryClipboard() override;

  void Paste(bool primary = false);
};

}

#endif
