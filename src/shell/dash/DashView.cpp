/*
 * Copyright (C) 2010-2014 Canonical Ltd
 *
 * This program is free software: you can redistribute it
 * and/or modify it under the terms of the GNU General
 * Public License version 3 as published by the Free
 * Software Foundation.
 *
 * This program is distributed in the hope that it will be
 * useful, but WITHOUT ANY WARRANTY; without even the
 * implied warranty of MERCHANTABILITY or FITNESS FOR A
 * PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program.  If not, see
 * <http://www.gnu.org/licenses/>.
 *
 * Authored by: Neil Jagdish Patel
 * <neil.patel@canonical.com>
 */

#include "DashView.h"

#include <unistd.h>
#include <xkbcommon/xkbcommon-keysyms.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unordered_set>

#include "nux/graphics/GraphicsEngine.h"

namespace unity::dash {
namespace {

namespace fs = std::filesystem;

constexpr int kColumns = 6;
constexpr int kPadX = 24;
constexpr int kSearchBarY = 20;
constexpr int kSearchBarH = 42;
constexpr int kHeaderY = 76;
constexpr int kGridTopY = 104;
constexpr int kLensBarH = 44;
constexpr int kIconSize = 48;
constexpr int kRowH = 104;
constexpr int kLensCount = 6;
constexpr int kLensBtnW = 58;

std::string ToLower(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

std::string Trim(std::string s) {
    auto const is_space = [](unsigned char c) { return std::isspace(c) != 0; };
    while (!s.empty() && is_space(static_cast<unsigned char>(s.front()))) {
        s.erase(s.begin());
    }
    while (!s.empty() && is_space(static_cast<unsigned char>(s.back()))) {
        s.pop_back();
    }
    return s;
}

std::string ResolveIconPath(std::string const& icon_name) {
    if (icon_name.empty()) {
        return {};
    }

    std::error_code ec;
    fs::path const direct(icon_name);
    if (direct.is_absolute() && fs::exists(direct, ec)) {
        return direct.string();
    }

    static std::array<char const*, 12> const kSearchDirs = {
        "/usr/share/icons/"
        "AdwaitaLegacy/48x48/apps",
        "/usr/share/icons/"
        "AdwaitaLegacy/48x48/legacy",
        "/usr/share/icons/"
        "AdwaitaLegacy/48x48/places",
        "/usr/share/icons/"
        "AdwaitaLegacy/48x48/"
        "categories",
        "/usr/share/icons/"
        "AdwaitaLegacy/48x48/devices",
        "/usr/share/icons/hicolor/"
        "48x48/apps",
        "/usr/share/icons/hicolor/"
        "scalable/apps",
        "/usr/share/icons/"
        "breeze-dark/apps/48",
        "/usr/share/icons/"
        "breeze-dark/apps/32",
        "/usr/share/icons/"
        "breeze-dark/apps/24",
        "/usr/share/icons/"
        "breeze-dark/apps/16",
        "/usr/share/pixmaps",
    };
    static std::array<char const*, 3> const kExts = {".png", ".svg", ""};

    for (char const* dir : kSearchDirs) {
        for (char const* ext : kExts) {
            fs::path const candidate = fs::path(dir) / (icon_name + ext);
            if (fs::is_regular_file(candidate, ec)) {
                return candidate.string();
            }
        }
    }

    return {};
}

std::vector<std::string> SplitExecArgs(std::string const& exec_line) {
    std::vector<std::string> args;
    std::string current;
    bool in_single = false;
    bool in_double = false;
    bool escaped = false;

    for (char const ch : exec_line) {
        if (escaped) {
            current.push_back(ch);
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
            if (!current.empty()) {
                args.push_back(std::move(current));
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }

    if (!current.empty()) {
        args.push_back(std::move(current));
    }

    // Remove freedesktop field codes (%f, %F,
    // %u, %U, %i, %c, %k, etc.)
    std::vector<std::string> cleaned;
    cleaned.reserve(args.size());
    for (auto& tok : args) {
        if (tok.size() == 2 && tok[0] == '%' && tok[1] != '%') {
            continue;
        }
        cleaned.push_back(std::move(tok));
    }
    return cleaned;
}

std::string LensTitle(DashLens lens) {
    switch (lens) {
        case DashLens::HOME:
            return "Applications";
        case DashLens::APPS:
            return "Installed "
                   "Applications";
        case DashLens::FILES:
            return "Files & Utilities";
        case DashLens::MUSIC:
            return "Music & Audio";
        case DashLens::VIDEO:
            return "Video";
        case DashLens::PHOTOS:
            return "Graphics & Photos";
    }
    return "Applications";
}

bool MatchesLens(DashAppEntry const& entry, DashLens lens) {
    if (lens == DashLens::HOME || lens == DashLens::APPS) {
        return true;
    }
    std::string const cats = ToLower(entry.categories);
    switch (lens) {
        case DashLens::FILES:
            return cats.find("system") != std::string::npos ||
                   cats.find("utility") != std::string::npos ||
                   cats.find(
                       "filemanage"
                       "r") != std::string::npos;
        case DashLens::MUSIC:
            return cats.find("audio") != std::string::npos ||
                   cats.find("music") != std::string::npos ||
                   cats.find("sound") != std::string::npos;
        case DashLens::VIDEO:
            return cats.find("video") != std::string::npos || cats.find(
                                                                  "audiovide"
                                                                  "o") != std::string::npos;
        case DashLens::PHOTOS:
            return cats.find(
                       "graphic"
                       "s") != std::string::npos ||
                   cats.find("photo") != std::string::npos ||
                   cats.find(
                       "photograph"
                       "y") != std::string::npos;
        default:
            return true;
    }
}

nux::RGBA TileTintForName(std::string const& name) {
    static std::array<nux::RGBA, 6> const kPalette = {
        nux::RGBA(0.42f, 0.24f, 0.36f, 0.85f), nux::RGBA(0.32f, 0.36f, 0.44f, 0.85f),
        nux::RGBA(0.56f, 0.30f, 0.18f, 0.85f), nux::RGBA(0.28f, 0.40f, 0.36f, 0.85f),
        nux::RGBA(0.46f, 0.34f, 0.22f, 0.85f), nux::RGBA(0.36f, 0.26f, 0.42f, 0.85f),
    };
    std::size_t h = 0;
    for (unsigned char const c : name) {
        h = h * 31 + c;
    }
    return kPalette[h % kPalette.size()];
}

}  // namespace

DashView::DashView(MockableBaseWindow* parent) : parent_(parent) {
    RefreshApplications();
}

DashView::~DashView() {
    ReleaseTextures();
}

void DashView::LoadTextures(std::string const& resources_dir) {
    auto& tm = nux::TextureManager::Instance();

    sheen_tex_ = tm.Load(resources_dir + "/dash_sheen.png");
    noise_tex_ = tm.Load(resources_dir + "/dash_noise.png", 0, 0, true);
    right_border_tex_ = tm.Load(resources_dir +
                                    "/dash_right_"
                                    "border_tile.png",
                                0, 0, true);
    bottom_border_tex_ = tm.Load(resources_dir +
                                     "/dash_bottom_"
                                     "border_tile.png",
                                 0, 0, true);
    bottom_right_corner_tex_ = tm.Load(resources_dir + "/dash_bottom_right_corner.png");
    glow_tex_ = tm.Load(resources_dir + "/launcher_icon_glow_62.png");

    search_magnify_tex_ = tm.Load(resources_dir + "/search_magnify.svg", 24, 24);
    search_close_tex_ = tm.Load(resources_dir + "/search_close.svg", 20, 20);

    static std::array<char const*, kLensCount> const kLensFiles = {
        "/lens-nav-home.svg",  "/lens-nav-app.svg",   "/lens-nav-file.svg",
        "/lens-nav-music.svg", "/lens-nav-video.svg", "/lens-nav-photo.svg",
    };

    lens_textures_.clear();
    int lens_ok = 0;
    for (char const* file : kLensFiles) {
        nux::TextureId const tex = tm.Load(resources_dir + file, 24, 24);
        if (tex) {
            ++lens_ok;
        }
        lens_textures_.push_back(tex);
    }

    std::cout << "[Unity-DashView] Unity 7 Dash "
                 "textures loaded ("
              << "sheen=" << (sheen_tex_ ? "OK" : "FALHA")
              << ", noise=" << (noise_tex_ ? "OK" : "FALHA")
              << ", right_border=" << (right_border_tex_ ? "OK" : "FALHA")
              << ", bottom_border=" << (bottom_border_tex_ ? "OK" : "FALHA")
              << ", corner=" << (bottom_right_corner_tex_ ? "OK" : "FALHA")
              << ", glow=" << (glow_tex_ ? "OK" : "FALHA")
              << ", magnify=" << (search_magnify_tex_ ? "OK" : "FALHA")
              << ", close=" << (search_close_tex_ ? "OK" : "FALHA") << ", lenses=" << lens_ok << "/"
              << kLensCount << ")" << std::endl;
}

void DashView::ReleaseTextures() {
    for (auto& entry : all_apps_) {
        entry.icon_tex = nux::kInvalidTextureId;
        entry.loaded_texture = false;
    }

    sheen_tex_ = nux::kInvalidTextureId;
    noise_tex_ = nux::kInvalidTextureId;
    right_border_tex_ = nux::kInvalidTextureId;
    bottom_border_tex_ = nux::kInvalidTextureId;
    bottom_right_corner_tex_ = nux::kInvalidTextureId;
    glow_tex_ = nux::kInvalidTextureId;
    search_magnify_tex_ = nux::kInvalidTextureId;
    search_close_tex_ = nux::kInvalidTextureId;
    lens_textures_.clear();
}

void DashView::RefreshApplications() {
    all_apps_.clear();
    std::unordered_set<std::string> seen_names;

    std::vector<fs::path> search_dirs = {"/usr/share/applications"};
    if (char const* home = std::getenv("HOME"); home && *home) {
        search_dirs.push_back(fs::path(home) / ".local/share/applications");
    }

    for (auto const& dir : search_dirs) {
        std::error_code ec;
        if (!fs::is_directory(dir, ec)) {
            continue;
        }

        for (auto const& item : fs::directory_iterator(dir, ec)) {
            if (ec) {
                break;
            }
            if (!item.is_regular_file(ec) || item.path().extension() != ".desktop") {
                continue;
            }

            std::ifstream file(item.path());
            if (!file.is_open()) {
                continue;
            }

            bool in_desktop_entry = false;
            bool is_application = false;
            bool no_display = false;
            bool hidden = false;
            DashAppEntry entry;
            entry.desktop_id = item.path().stem().string();

            std::string line;
            while (std::getline(file, line)) {
                line = Trim(std::move(line));
                if (line.empty() || line[0] == '#') {
                    continue;
                }
                if (line[0] == '[') {
                    in_desktop_entry = (line ==
                                        "[Desktop "
                                        "Entry]");
                    continue;
                }
                if (!in_desktop_entry) {
                    continue;
                }

                auto const eq = line.find('=');
                if (eq == std::string::npos) {
                    continue;
                }
                std::string const key = Trim(line.substr(0, eq));
                std::string const val = Trim(line.substr(eq + 1));

                if (key == "Type") {
                    is_application = (val ==
                                      "Applicati"
                                      "on");
                } else if (key == "NoDisplay") {
                    no_display = (ToLower(val) == "true");
                } else if (key == "Hidden") {
                    hidden = (ToLower(val) == "true");
                } else if (key == "Name" && entry.name.empty()) {
                    entry.name = val;
                } else if (key == "Exec" && entry.exec.empty()) {
                    entry.exec = val;
                } else if (key == "Icon" && entry.icon_name.empty()) {
                    entry.icon_name = val;
                } else if (key ==
                               "Categorie"
                               "s" &&
                           entry.categories.empty()) {
                    entry.categories = val;
                } else if (key ==
                               "StartupWMCla"
                               "ss" &&
                           entry.wm_class.empty()) {
                    entry.wm_class = val;
                }
            }

            if (!is_application || no_display || hidden || entry.name.empty() ||
                entry.exec.empty()) {
                continue;
            }

            std::string const key_name = ToLower(entry.name);
            if (!seen_names.insert(key_name).second) {
                continue;
            }

            entry.icon_path = ResolveIconPath(entry.icon_name);
            all_apps_.push_back(std::move(entry));
        }
    }

    std::sort(all_apps_.begin(), all_apps_.end(), [](DashAppEntry const& a, DashAppEntry const& b) {
        return ToLower(a.name) < ToLower(b.name);
    });

    RebuildFilteredList();
    std::cout << "[Unity-DashView] Indexed " << all_apps_.size() << " desktop applications"
              << std::endl;
}

DashAppEntry const* DashView::FindAppByIdOrTitle(std::string const& app_id,
                                                 std::string const& title) const {
    std::string const id_l = ToLower(Trim(app_id));
    std::string const title_l = ToLower(Trim(title));

    auto matches = [](std::string const& needle, DashAppEntry const& app) -> bool {
        if (needle.empty()) {
            return false;
        }
        if (ToLower(app.desktop_id) == needle || ToLower(app.wm_class) == needle ||
            ToLower(app.name) == needle) {
            return true;
        }
        auto const args = SplitExecArgs(app.exec);
        if (!args.empty()) {
            std::string const bin = ToLower(fs::path(args[0]).filename().string());
            if (bin == needle) {
                return true;
            }
        }
        return false;
    };

    if (!id_l.empty()) {
        for (auto const& app : all_apps_) {
            if (matches(id_l, app)) {
                return &app;
            }
        }
    }
    if (!title_l.empty()) {
        for (auto const& app : all_apps_) {
            if (matches(title_l, app)) {
                return &app;
            }
        }
    }
    return nullptr;
}

void DashView::RebuildFilteredList() {
    filtered_indices_.clear();
    std::string const q = ToLower(Trim(search_query_));

    for (std::size_t i = 0; i < all_apps_.size(); ++i) {
        auto const& app = all_apps_[i];
        if (!MatchesLens(app, active_lens_)) {
            continue;
        }
        if (!q.empty()) {
            std::string const name_l = ToLower(app.name);
            std::string const cats_l = ToLower(app.categories);
            if (name_l.find(q) == std::string::npos && cats_l.find(q) == std::string::npos) {
                continue;
            }
        }
        filtered_indices_.push_back(i);
    }

    selected_index_ = filtered_indices_.empty() ? -1 : 0;
    hovered_index_ = -1;
    scroll_y_ = 0.0f;
}

void DashView::EnsureSelectionVisible() {
    if (selected_index_ < 0 || filtered_indices_.empty()) {
        return;
    }

    auto const& geo = GetGeometry();
    int const grid_h = std::max(kRowH, geo.height - kLensBarH - kGridTopY);
    int const row = selected_index_ / kColumns;
    float const row_top = static_cast<float>(row * kRowH);
    float const row_bot = row_top + static_cast<float>(kRowH);

    if (row_top < scroll_y_) {
        scroll_y_ = row_top;
    } else if (row_bot > scroll_y_ + static_cast<float>(grid_h)) {
        scroll_y_ = row_bot - static_cast<float>(grid_h);
    }
    if (scroll_y_ < 0.0f) {
        scroll_y_ = 0.0f;
    }
}

void DashView::AboutToShow() {
    if (all_apps_.empty()) {
        RefreshApplications();
    }
    search_query_.clear();
    active_lens_ = DashLens::HOME;
    RebuildFilteredList();
}

void DashView::AboutToHide() {
    hovered_index_ = -1;
    hovered_lens_ = -1;
    close_hovered_ = false;
}

void DashView::Resize(int width, int height) {
    int const safe_w = width > 0 ? width : 920;
    int const safe_h = height > 0 ? height : 620;

    SetMinimumSize(safe_w, safe_h);
    SetMaximumSize(safe_w, safe_h);
    SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));

    if (parent_) {
        parent_->SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));
    }
}

std::string DashView::TruncateText(nux::GraphicsEngine& gfx_context, std::string const& text,
                                   float max_width) const {
    if (!gfx_context.IsFontLoaded() || gfx_context.MeasureTextWidth(text) <= max_width) {
        return text;
    }

    std::string out = text;
    while (!out.empty() && gfx_context.MeasureTextWidth(out + "...") > max_width) {
        out.pop_back();
    }
    return out + "...";
}

void DashView::LaunchEntry(DashAppEntry const& entry) {
    auto const args = SplitExecArgs(entry.exec);
    if (args.empty()) {
        return;
    }

    std::cout << "[Unity-DashView] Launching: " << entry.name << " (" << args[0] << ")"
              << std::endl;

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

    if (app_launched)
        app_launched(entry.name);
    if (request_hide)
        request_hide();
}

void DashView::SetOpenProgress(float progress) {
    open_progress_ = std::clamp(progress, 0.0f, 1.0f);
}

void DashView::Draw(nux::GraphicsEngine& gfx_context, bool /*force_draw*/) {
    nux::Geometry const& geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0 || open_progress_ <= 0.001f) {
        return;
    }

    float const p = open_progress_;
    int const slide_x = geo.x - static_cast<int>((1.0f - p) * 28.0f);
    gfx_context.PushClippingRectangle(geo);

    // In official Unity 7 dash_*_border_tile.png
    // (50px wide/tall):
    //   0..9  : transparent inner overlap
    //   10    : crisp 1px inner white border
    //   11..38: 28px translucent frosted glass
    //   frame (blurred backdrop shows through!) 39
    //   : crisp 1px outer white border 40..49: 10px
    //   soft outer drop shadow
    constexpr int kDashContentInset = 40;
    int const content_w = std::max(0, geo.width - kDashContentInset);
    int const content_h = std::max(0, geo.height - kDashContentInset);

    // Classic Unity 7 translucent aubergine
    // vertical gradient (stops at inner edge of
    // glass frame)
    gfx_context.QRP_ColorGradientV(slide_x, geo.y, content_w, content_h,
                                   nux::RGBA(0.19f, 0.05f, 0.14f, 0.78f * p),
                                   nux::RGBA(0.10f, 0.03f, 0.08f, 0.84f * p));

    // Subtle frosted grain
    if (noise_tex_) {
        gfx_context.QRP_1TexTiled(slide_x, geo.y, content_w, content_h, noise_tex_,
                                  nux::RGBA(1.0f, 1.0f, 1.0f, 0.07f * p));
    }

    // Iconic diagonal Unity sheen
    auto& tm = nux::TextureManager::Instance();
    if (auto const* sh = tm.Get(sheen_tex_)) {
        int const sheen_h = std::min(content_h, static_cast<int>(sh->height));
        gfx_context.QRP_1Tex(slide_x, geo.y, content_w, sheen_h, sheen_tex_,
                             nux::RGBA(1.0f, 1.0f, 1.0f, 0.22f * p));
    }

    // Subtle top inner highlight (right/bottom
    // inner & outer borders come from the official
    // PNGs)
    gfx_context.QRP_Color(slide_x, geo.y, content_w, 1, nux::RGBA(1.0f, 1.0f, 1.0f, 0.14f * p));

    auto const* corner = tm.Get(bottom_right_corner_tex_);
    nux::RGBA const frame_tint(1.0f, 0.90f, 0.82f, 0.95f * p);
    if (auto const* rb = tm.Get(right_border_tex_)) {
        int const bw = rb->width;
        int const bh = corner ? corner->height : 0;
        gfx_context.QRP_1TexTiled(slide_x + geo.width - bw, geo.y, bw, std::max(0, geo.height - bh),
                                  right_border_tex_, frame_tint);
    }
    if (auto const* bb = tm.Get(bottom_border_tex_)) {
        int const bh = bb->height;
        int const bw = corner ? corner->width : 0;
        gfx_context.QRP_1TexTiled(slide_x, geo.y + geo.height - bh, std::max(0, geo.width - bw), bh,
                                  bottom_border_tex_, frame_tint);
    }
    if (corner) {
        int const cw = corner->width;
        int const ch = corner->height;
        gfx_context.QRP_1Tex(slide_x + geo.width - cw, geo.y + geo.height - ch, cw, ch,
                             bottom_right_corner_tex_, frame_tint);
    }

    // Continuous warm Ubuntu orange 1px outer
    // accent curving seamlessly around the 14px
    // corner
    nux::RGBA const orange_edge(0.91f, 0.33f, 0.13f, 0.50f * p);
    int const outer_w = std::max(0, geo.width - 10);
    int const outer_h = std::max(0, geo.height - 10);
    gfx_context.QRP_BorderRect(slide_x - 16, geo.y - 16, outer_w + 16, outer_h + 16, 14.0f, 1.0f,
                               nux::RGBA(0.0f, 0.0f, 0.0f, 0.0f), orange_edge);

    gfx_context.PopClippingRectangle();
}

void DashView::DrawContent(nux::GraphicsEngine& gfx_context, bool force_draw) {
    nux::Geometry const& geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0 || open_progress_ <= 0.001f) {
        return;
    }

    float const p = open_progress_;
    gfx_context.PushClippingRectangle(geo);

    nux::RGBA const text_white(0.95f, 0.94f, 0.92f, 0.98f * p);
    nux::RGBA const text_muted(0.82f, 0.76f, 0.80f, 0.65f * p);
    nux::RGBA const text_shadow(0.0f, 0.0f, 0.0f, 0.65f);

    constexpr int kDashContentInset = 40;
    int const content_w = std::max(0, geo.width - kDashContentInset);
    int const content_h = std::max(0, geo.height - kDashContentInset);

    // 1. Classic Unity Search Bar
    int const sb_x = geo.x + kPadX;
    int const sb_y = geo.y + kSearchBarY;
    int const sb_w = std::max(120, content_w - kPadX * 2);

    gfx_context.QRP_BorderRect(sb_x, sb_y, sb_w, kSearchBarH, 4.0f, 1.0f,
                               nux::RGBA(0.0f, 0.0f, 0.0f, 0.28f),
                               nux::RGBA(1.0f, 1.0f, 1.0f, 0.34f));

    if (search_magnify_tex_) {
        gfx_context.QRP_1Tex(sb_x + 12, sb_y + (kSearchBarH - 22) / 2, 22, 22, search_magnify_tex_,
                             nux::RGBA(1.0f, 1.0f, 1.0f, 0.88f));
    }

    if (gfx_context.IsFontLoaded()) {
        float const sy = static_cast<float>(sb_y) +
                         (static_cast<float>(kSearchBarH) - gfx_context.GetFontHeight()) * 0.5f;
        float const sx = static_cast<float>(sb_x + 44);
        if (search_query_.empty()) {
            gfx_context.DrawText("Search your computer", sx, sy, text_muted);
        } else {
            gfx_context.DrawText(search_query_ + "|", sx, sy + 1.0f, text_shadow);
            gfx_context.DrawText(search_query_ + "|", sx, sy, text_white);
        }
    }

    if (!search_query_.empty() && search_close_tex_) {
        gfx_context.QRP_1Tex(sb_x + sb_w - 32, sb_y + (kSearchBarH - 20) / 2, 20, 20,
                             search_close_tex_,
                             nux::RGBA(1.0f, 1.0f, 1.0f, close_hovered_ ? 1.0f : 0.72f));
    }

    // 2. Category header
    std::string const header_text =
        LensTitle(active_lens_) + " (" + std::to_string(filtered_indices_.size()) + ")";
    if (gfx_context.IsFontLoaded()) {
        gfx_context.DrawText(header_text, static_cast<float>(sb_x),
                             static_cast<float>(geo.y + kHeaderY + 1), text_shadow);
        gfx_context.DrawText(header_text, static_cast<float>(sb_x),
                             static_cast<float>(geo.y + kHeaderY), text_white);
    }
    gfx_context.QRP_Color(sb_x, geo.y + kGridTopY - 6, sb_w, 1, nux::RGBA(1.0f, 1.0f, 1.0f, 0.14f));

    // 3. 6-column Application Grid (clipped between
    // header and bottom lens bar)
    int const grid_y = geo.y + kGridTopY;
    int const grid_h = std::max(0, content_h - kLensBarH - kGridTopY);
    nux::Geometry const grid_clip(sb_x, grid_y, sb_w, grid_h);
    gfx_context.PushClippingRectangle(grid_clip);

    int const cell_w = std::max(64, sb_w / kColumns);

    for (std::size_t idx = 0; idx < filtered_indices_.size(); ++idx) {
        int const row = static_cast<int>(idx) / kColumns;
        int const col = static_cast<int>(idx) % kColumns;
        int const cx = sb_x + col * cell_w;
        int const cy = grid_y + row * kRowH - static_cast<int>(scroll_y_);

        if (cy + kRowH < grid_y || cy > grid_y + grid_h) {
            continue;
        }

        auto& entry = all_apps_[filtered_indices_[idx]];
        bool const is_selected = (static_cast<int>(idx) == selected_index_);
        bool const is_hovered = (static_cast<int>(idx) == hovered_index_);

        if (is_selected || is_hovered) {
            if (glow_tex_) {
                gfx_context.QRP_1Tex(cx + (cell_w - 68) / 2, cy + 2, 68, 68, glow_tex_,
                                     nux::RGBA(1.0f, 1.0f, 1.0f, is_hovered ? 0.55f : 0.35f));
            }
            gfx_context.QRP_BorderRect(cx + 4, cy + 2, cell_w - 8, kRowH - 8, 6.0f, 1.0f,
                                       nux::RGBA(1.0f, 1.0f, 1.0f, is_hovered ? 0.18f : 0.12f),
                                       nux::RGBA(1.0f, 1.0f, 1.0f, is_selected ? 0.55f : 0.30f));
        }

        // Lazy-load app icon texture when tile
        // becomes visible
        if (!entry.loaded_texture) {
            entry.loaded_texture = true;
            if (!entry.icon_path.empty()) {
                entry.icon_tex =
                    nux::TextureManager::Instance().Load(entry.icon_path, kIconSize, kIconSize);
            }
        }

        int const ix = cx + (cell_w - kIconSize) / 2;
        int const iy = cy + 12;
        if (entry.icon_tex) {
            gfx_context.QRP_1Tex(ix, iy, kIconSize, kIconSize, entry.icon_tex);
        } else {
            gfx_context.QRP_BorderRect(ix, iy, kIconSize, kIconSize, 8.0f, 1.0f,
                                       TileTintForName(entry.name),
                                       nux::RGBA(1.0f, 1.0f, 1.0f, 0.25f));
            if (gfx_context.IsFontLoaded() && !entry.name.empty()) {
                std::string const mono(
                    1, static_cast<char>(std::toupper(static_cast<unsigned char>(entry.name[0]))));
                float const mw = gfx_context.MeasureTextWidth(mono);
                gfx_context.DrawText(
                    mono, static_cast<float>(ix) + (static_cast<float>(kIconSize) - mw) * 0.5f,
                    static_cast<float>(iy) +
                        (static_cast<float>(kIconSize) - gfx_context.GetFontHeight()) * 0.5f,
                    text_white);
            }
        }

        if (gfx_context.IsFontLoaded()) {
            std::string const lbl =
                TruncateText(gfx_context, entry.name, static_cast<float>(cell_w - 14));
            float const lw = gfx_context.MeasureTextWidth(lbl);
            float const lx = static_cast<float>(cx) + (static_cast<float>(cell_w) - lw) * 0.5f;
            float const ly = static_cast<float>(iy + kIconSize + 8);
            gfx_context.DrawText(lbl, lx, ly + 1.0f, text_shadow);
            gfx_context.DrawText(lbl, lx, ly, text_white);
        }
    }

    if (filtered_indices_.empty() && gfx_context.IsFontLoaded()) {
        std::string const empty_msg = "No applications found";
        float const mw = gfx_context.MeasureTextWidth(empty_msg);
        gfx_context.DrawText(empty_msg,
                             static_cast<float>(sb_x) + (static_cast<float>(sb_w) - mw) * 0.5f,
                             static_cast<float>(grid_y) + 40.0f, text_muted);
    }

    gfx_context.PopClippingRectangle();

    // 4. Bottom Lens/Scope Navigation Bar (inset to
    // match rounded Dash border)
    int const lens_bar_y = geo.y + content_h - kLensBarH;
    gfx_context.QRP_Color(geo.x, lens_bar_y, content_w, kLensBarH,
                          nux::RGBA(0.0f, 0.0f, 0.0f, 0.30f));
    gfx_context.QRP_Color(geo.x, lens_bar_y, content_w, 1, nux::RGBA(1.0f, 1.0f, 1.0f, 0.14f));

    int const total_lens_w = kLensCount * kLensBtnW;
    int const lens_start_x = geo.x + (content_w - total_lens_w) / 2;

    for (int i = 0; i < kLensCount; ++i) {
        int const bx = lens_start_x + i * kLensBtnW;
        bool const is_active = (static_cast<int>(active_lens_) == i);
        bool const is_hov = (hovered_lens_ == i);

        if (is_active || is_hov) {
            gfx_context.QRP_RoundedRect(bx + 6, lens_bar_y + 5, kLensBtnW - 12, kLensBarH - 10,
                                        4.0f,
                                        nux::RGBA(1.0f, 1.0f, 1.0f, is_active ? 0.14f : 0.08f));
        }

        if (i < static_cast<int>(lens_textures_.size()) && lens_textures_[i]) {
            gfx_context.QRP_1Tex(
                bx + (kLensBtnW - 24) / 2, lens_bar_y + (kLensBarH - 24) / 2, 24, 24,
                lens_textures_[i],
                nux::RGBA(1.0f, 1.0f, 1.0f, is_active ? 1.0f : (is_hov ? 0.85f : 0.45f)));
        }

        if (is_active) {
            gfx_context.QRP_RoundedRect(bx + 14, lens_bar_y + kLensBarH - 4, kLensBtnW - 28, 3,
                                        1.5f, nux::RGBA(0.91f, 0.33f, 0.13f, 1.0f));
        }
    }

    nux::View::DrawContent(gfx_context, force_draw);
    gfx_context.PopClippingRectangle();
}

bool DashView::HandleMouseMove(float x, float y) {
    auto const& geo = GetGeometry();
    constexpr int kDashContentInset = 40;
    int const content_w = std::max(0, geo.width - kDashContentInset);
    int const content_h = std::max(0, geo.height - kDashContentInset);
    int const sb_x = geo.x + kPadX;
    int const sb_y = geo.y + kSearchBarY;
    int const sb_w = std::max(120, content_w - kPadX * 2);

    bool const prev_close = close_hovered_;
    int const prev_idx = hovered_index_;
    int const prev_lens = hovered_lens_;

    close_hovered_ = !search_query_.empty() && x >= static_cast<float>(sb_x + sb_w - 36) &&
                     x <= static_cast<float>(sb_x + sb_w - 4) && y >= static_cast<float>(sb_y) &&
                     y <= static_cast<float>(sb_y + kSearchBarH);

    hovered_lens_ = -1;
    int const lens_bar_y = geo.y + content_h - kLensBarH;
    if (y >= static_cast<float>(lens_bar_y) && y <= static_cast<float>(geo.y + content_h)) {
        int const total_lens_w = kLensCount * kLensBtnW;
        int const lens_start_x = geo.x + (content_w - total_lens_w) / 2;
        if (x >= static_cast<float>(lens_start_x) &&
            x < static_cast<float>(lens_start_x + total_lens_w)) {
            hovered_lens_ = static_cast<int>((x - static_cast<float>(lens_start_x)) / kLensBtnW);
        }
    }

    hovered_index_ = -1;
    int const grid_y = geo.y + kGridTopY;
    int const grid_h = std::max(0, content_h - kLensBarH - kGridTopY);
    if (x >= static_cast<float>(sb_x) && x < static_cast<float>(sb_x + sb_w) &&
        y >= static_cast<float>(grid_y) && y < static_cast<float>(grid_y + grid_h)) {
        int const cell_w = std::max(64, sb_w / kColumns);
        int const col = static_cast<int>((x - static_cast<float>(sb_x)) / cell_w);
        int const row = static_cast<int>((y - static_cast<float>(grid_y) + scroll_y_) / kRowH);
        if (col >= 0 && col < kColumns && row >= 0) {
            int const idx = row * kColumns + col;
            if (idx >= 0 && idx < static_cast<int>(filtered_indices_.size())) {
                hovered_index_ = idx;
                selected_index_ = idx;
            }
        }
    }

    return prev_close != close_hovered_ || prev_idx != hovered_index_ || prev_lens != hovered_lens_;
}

bool DashView::HandleMouseLeave() {
    bool const changed = close_hovered_ || hovered_index_ != -1 || hovered_lens_ != -1;
    close_hovered_ = false;
    hovered_index_ = -1;
    hovered_lens_ = -1;
    return changed;
}

bool DashView::HandleMouseClick(float x, float y) {
    HandleMouseMove(x, y);

    if (close_hovered_ && !search_query_.empty()) {
        search_query_.clear();
        RebuildFilteredList();
        return true;
    }

    if (hovered_lens_ >= 0 && hovered_lens_ < kLensCount) {
        active_lens_ = static_cast<DashLens>(hovered_lens_);
        RebuildFilteredList();
        return true;
    }

    if (hovered_index_ >= 0 && hovered_index_ < static_cast<int>(filtered_indices_.size())) {
        selected_index_ = hovered_index_;
        LaunchEntry(all_apps_[filtered_indices_[static_cast<std::size_t>(hovered_index_)]]);
        return true;
    }

    return false;
}

bool DashView::HandleScroll(double delta_y) {
    auto const& geo = GetGeometry();
    constexpr int kDashContentInset = 40;
    int const content_h = std::max(0, geo.height - kDashContentInset);
    int const grid_h = std::max(0, content_h - kLensBarH - kGridTopY);
    int const rows = (static_cast<int>(filtered_indices_.size()) + kColumns - 1) / kColumns;
    float const max_scroll = std::max(0.0f, static_cast<float>(rows * kRowH - grid_h));

    float const prev = scroll_y_;
    scroll_y_ = std::clamp(scroll_y_ + static_cast<float>(delta_y * 48.0), 0.0f, max_scroll);
    return scroll_y_ != prev;
}

bool DashView::HandleKeyPress(uint32_t keyval, uint32_t unicode_char) {
    if (keyval == XKB_KEY_Escape) {
        if (request_hide)
            request_hide();
        return true;
    }

    if (keyval == XKB_KEY_Return || keyval == XKB_KEY_KP_Enter) {
        if (selected_index_ >= 0 && selected_index_ < static_cast<int>(filtered_indices_.size())) {
            LaunchEntry(all_apps_[filtered_indices_[static_cast<std::size_t>(selected_index_)]]);
            return true;
        }
        return false;
    }

    if (keyval == XKB_KEY_BackSpace) {
        if (!search_query_.empty()) {
            search_query_.pop_back();
            RebuildFilteredList();
            return true;
        }
        return false;
    }

    int const count = static_cast<int>(filtered_indices_.size());
    if (count > 0) {
        if (keyval == XKB_KEY_Left && selected_index_ > 0) {
            --selected_index_;
            EnsureSelectionVisible();
            return true;
        }
        if (keyval == XKB_KEY_Right && selected_index_ + 1 < count) {
            ++selected_index_;
            EnsureSelectionVisible();
            return true;
        }
        if (keyval == XKB_KEY_Up && selected_index_ - kColumns >= 0) {
            selected_index_ -= kColumns;
            EnsureSelectionVisible();
            return true;
        }
        if (keyval == XKB_KEY_Down) {
            selected_index_ = std::min(count - 1, selected_index_ + kColumns);
            EnsureSelectionVisible();
            return true;
        }
    }

    if (unicode_char >= 32 && unicode_char <= 126) {
        search_query_.push_back(static_cast<char>(unicode_char));
        RebuildFilteredList();
        return true;
    }

    return false;
}

}  // namespace unity::dash
