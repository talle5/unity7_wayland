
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
 * Authored by: Jamal Fanaian <j@jamalfanaian.com>
 */


#include "../Nux/BaseWindow.h"
#include "../Nux/WindowCompositor.h"

#include "QuicklistView.h"
#include "QuicklistManager.h"

namespace unity
{

QuicklistManager* QuicklistManager::_default = 0;

/* static */
QuicklistManager* QuicklistManager::Default()
{
  if (!_default)
    _default = new QuicklistManager();
  return _default;
}

void QuicklistManager::Destroy()
{
  delete _default;
  _default = 0;
}

QuicklistManager::QuicklistManager()
{
  _current_quicklist = 0;
}

QuicklistManager::~QuicklistManager()
{
}

std::shared_ptr<QuicklistView> QuicklistManager::Current()
{
  return _current_quicklist;
}

bool QuicklistManager::RegisterQuicklist(std::shared_ptr<QuicklistView> const& quicklist)
{
  if (std::find(_quicklist_list.begin(), _quicklist_list.end(), quicklist) != _quicklist_list.end())
  {
    // quicklist has already been registered
    g_warning("Attempted to register a quicklist that was previously registered");
    return false;
  }

  _quicklist_list.push_back(quicklist);

  quicklist->sigVisible.connect([this](auto const([this](auto const&... args) { QuicklistManager::RecvShowQuicklist(args...); })... args) { QuicklistManager::RecvShowQuicklist(args...); });
  quicklist->sigHidden.connect([this](auto const([this](auto const&... args) { QuicklistManager::RecvHideQuicklist(args...); })... args) { QuicklistManager::RecvHideQuicklist(args...); });

  return true;
}

void QuicklistManager::ShowQuicklist(std::shared_ptr<QuicklistView> const& quicklist,
                                     int tip_x, int tip_y, 
                                     bool restore_input_focus, bool hide_existing_if_open)
{
  if (_current_quicklist == quicklist)
    return;

  if (hide_existing_if_open && _current_quicklist)
  {
    HideQuicklist(_current_quicklist);
  }

  quicklist->ShowQuicklistWithTipAt(tip_x, tip_y, restore_input_focus);
  nux::GetWindowCompositor().SetKeyFocusArea(quicklist.get());
}

void QuicklistManager::MoveQuicklist(std::shared_ptr<QuicklistView> const& quicklist, int x, int y)
{
  quicklist->SetQuicklistPosition(x, y);
}

void QuicklistManager::HideQuicklist(std::shared_ptr<QuicklistView> const& quicklist)
{
  quicklist->Hide();
}

void QuicklistManager::RecvShowQuicklist(nux::BaseWindow* window)
{
  QuicklistView* quicklist = (QuicklistView*) window;

  _current_quicklist = quicklist;

  quicklist_opened.emit(std::shared_ptr<QuicklistView>(quicklist));
}

void QuicklistManager::RecvHideQuicklist(nux::BaseWindow* window)
{
  QuicklistView* quicklist = (QuicklistView*) window;

  if (_current_quicklist == quicklist)
  {
    _current_quicklist = 0;
  }

  quicklist_closed.emit(std::shared_ptr<QuicklistView>(quicklist));
}

} // NAMESPACE
