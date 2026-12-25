#include <unistd.h>

#include <cctype>
#include <iostream>
#include <unordered_map>

#include "ShellState.h"

namespace unity::shell {

namespace {

std::string ToLower(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

std::vector<std::string> SplitCommand(std::string const& cmd) {
    std::vector<std::string> args;
    std::string cur;
    bool in_single = false;
    bool in_double = false;
    bool escaped = false;

    for (char ch : cmd) {
        if (escaped) {
            cur.push_back(ch);
            escaped = false;
            continue;
        }
        if (ch == '\\' && !in_single) {
            escaped = true;
            continue;
        }
        if (ch == '\'' && !in_double) {
            in_single = !in_single;
            continue;
        }
        if (ch == '"' && !in_single) {
            in_double = !in_double;
            continue;
        }
        if (std::isspace(static_cast<unsigned char>(ch)) && !in_single && !in_double) {
            if (!cur.empty()) {
                args.push_back(std::move(cur));
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        args.push_back(std::move(cur));
    }
    return args;
}

bool MatchesPinnedTokens(std::string const& app_id_l, std::string const& title_l,
                         std::vector<std::string> const& tokens) {
    for (auto const& tok : tokens) {
        if (!app_id_l.empty() && app_id_l == tok) {
            return true;
        }
    }
    for (auto const& tok : tokens) {
        if (!app_id_l.empty() && app_id_l.find(tok) != std::string::npos) {
            return true;
        }
        if (!title_l.empty() && title_l == tok) {
            return true;
        }
    }
    return false;
}

nux::RGBA ColorForAppKey(std::string const& key) {
    std::size_t h = 2166136261u;
    for (unsigned char c : key) {
        h ^= c;
        h *= 16777619u;
    }
    static nux::RGBA const kPalette[] = {
        nux::RGBA(0.24f, 0.36f, 0.56f, 0.92f), nux::RGBA(0.56f, 0.28f, 0.20f, 0.92f),
        nux::RGBA(0.22f, 0.45f, 0.36f, 0.92f), nux::RGBA(0.46f, 0.24f, 0.44f, 0.92f),
        nux::RGBA(0.50f, 0.38f, 0.18f, 0.92f),
    };
    return kPalette[h % (sizeof(kPalette) / sizeof(kPalette[0]))];
}

}  // namespace

void SpawnCommand(std::string const& cmd) {
    auto const args = SplitCommand(cmd);
    if (args.empty()) {
        return;
    }

    std::cout << "[Unity-Launcher] Launching: " << cmd << std::endl;
    pid_t const pid = fork();
    if (pid == 0) {
        setsid();
        std::vector<char*> argv;
        argv.reserve(args.size() + 1);
        for (auto const& arg : args) {
            argv.push_back(const_cast<char*>(arg.c_str()));
        }
        argv.push_back(nullptr);
        execvp(argv[0], argv.data());
        _exit(127);
    }
}

void DrainFd(int fd) {
    uint64_t val = 0;
    while (read(fd, &val, sizeof(val)) > 0) {
    }
}

void SyncDesktopState(ShellClientState* state) {
    if (!state || !state->bridge) {
        return;
    }

    auto const desktop = state->bridge->GetDesktopState();

    // 1. Update Panel active window state (id,
    // title, maximized)
    if (state->panel && state->panel->panel_view) {
        auto* pv = state->panel->panel_view;
        if (pv->GetActiveTitle() != desktop.active_title ||
            pv->GetActiveWindowId() != desktop.active_window_id ||
            pv->IsActiveWindowMaximized() != desktop.active_window_maximized) {
            pv->SetActiveWindowState(desktop.active_window_id, desktop.active_title,
                                     desktop.active_window_maximized);
            state->panel->needs_redraw = true;
        }
    }

    if (!state->launcher_model) {
        return;
    }

    // 2. Reset all pinned favorites
    struct GroupInfo {
        std::string app_id;
        std::string title;
        bool active = false;
        std::vector<uint64_t> ids;
    };

    std::vector<GroupInfo> pinned_groups(state->pinned_favorites.size());
    std::unordered_map<std::string, GroupInfo> dynamic_groups;

    for (auto const& win : desktop.windows) {
        std::string const app_id_l = ToLower(win.app_id);
        std::string const title_l = ToLower(win.title);

        bool matched_pinned = false;
        for (std::size_t i = 0; i < state->pinned_favorites.size(); ++i) {
            if (MatchesPinnedTokens(app_id_l, title_l, state->pinned_favorites[i].match_tokens)) {
                auto& g = pinned_groups[i];
                if (g.app_id.empty())
                    g.app_id = win.app_id;
                if (g.title.empty())
                    g.title = win.title;
                g.active = g.active || win.active;
                g.ids.push_back(win.id);
                matched_pinned = true;
                break;
            }
        }

        if (!matched_pinned) {
            std::string key = !app_id_l.empty() ? app_id_l : title_l;
            if (key.empty()) {
                key = "app-" + std::to_string(win.id);
            }
            auto& g = dynamic_groups[key];
            if (g.app_id.empty())
                g.app_id = win.app_id.empty() ? key : win.app_id;
            if (g.title.empty())
                g.title = win.title;
            g.active = g.active || win.active;
            g.ids.push_back(win.id);
        }
    }

    for (std::size_t i = 0; i < state->pinned_favorites.size(); ++i) {
        auto& icon = state->pinned_favorites[i].icon;
        auto const& g = pinned_groups[i];
        bool const is_running = !g.ids.empty();
        icon->SetRunning(is_running);
        icon->SetActive(g.active);
        icon->SetWindowIds(g.ids);
        if (is_running && !g.title.empty()) {
            icon->SetTooltipText(g.title);
        }
    }

    // 3. Remove stale dynamic running app icons
    for (auto it = state->dynamic_icons.begin(); it != state->dynamic_icons.end();) {
        if (dynamic_groups.find(it->first) == dynamic_groups.end()) {
            state->launcher_model->RemoveIcon(it->second);
            it = state->dynamic_icons.erase(it);
        } else {
            ++it;
        }
    }

    // 4. Add or update dynamic running app icons
    int dynamic_prio = 50;
    for (auto const& [key, g] : dynamic_groups) {
        auto it = state->dynamic_icons.find(key);
        if (it == state->dynamic_icons.end()) {
            std::string short_label = !g.title.empty() ? g.title.substr(0, 4) : key.substr(0, 4);
            auto icon = std::make_shared<unity::launcher::LauncherIcon>(
                unity::launcher::IconType::APPLICATION, g.title, short_label, ColorForAppKey(key),
                unity::launcher::LauncherIcon::Position::FLOATING, dynamic_prio++);
            icon->SetPinned(false);
            icon->SetAppId(key);
            icon->SetRunning(true);
            icon->SetActive(g.active);
            icon->SetWindowIds(g.ids);

            if (state->dash && state->dash->dash_view) {
                if (auto const* entry =
                        state->dash->dash_view->FindAppByIdOrTitle(g.app_id, g.title)) {
                    if (!entry->icon_path.empty()) {
                        icon->SetIconPath(entry->icon_path);
                    }
                    if (!entry->name.empty()) {
                        icon->SetTooltipText(entry->name);
                    }
                }
            }

            state->dynamic_icons.emplace(key, icon);
            state->launcher_model->AddIcon(icon);
        } else {
            auto& icon = it->second;
            icon->SetRunning(true);
            icon->SetActive(g.active);
            icon->SetWindowIds(g.ids);
            if (!g.title.empty()) {
                icon->SetTooltipText(g.title);
            }
        }
    }

    if (state->launcher) {
        state->launcher->needs_redraw = true;
    }
}

}  // namespace unity::shell
