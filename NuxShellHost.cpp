#include "NuxShellHost.h"

#include "Nux/Layout.h"
#include "Nux/PaintLayer.h"
#include "NuxGraphics/GraphicsEngine.h"
#include "launcher/Launcher.h"
#include "launcher/LauncherModel.h"
#include "launcher/LauncherOptions.h"
#include "panel/PanelView.h"
#include "unity-shared/MockableBaseWindow.h"

#include <gtk4-layer-shell.h>
#include <gtk/gtk.h>

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

#ifndef UNITY_RESOURCES_DIR
#define UNITY_RESOURCES_DIR "resources"
#endif

namespace
{

constexpr int kTopPanelHeight = 24;
constexpr int kLauncherWidth = 64;

struct NuxWindowSurface
{
    std::string name;
    GtkWidget *window = nullptr;
    GtkWidget *gl_area = nullptr;
    std::unique_ptr<nux::BaseWindow> nux_window;
    unity::panel::PanelView *panel_view = nullptr;
    unity::launcher::Launcher *launcher_view = nullptr;
    nux::GraphicsEngine engine;
    int logical_width = 1;
    int logical_height = 1;
    bool first_frame_logged = false;
    bool is_launcher = false;

    ~NuxWindowSurface()
    {
        delete panel_view;
        panel_view = nullptr;
        delete launcher_view;
        launcher_view = nullptr;
    }
};

void OnRealize(GtkGLArea *area, gpointer user_data)
{
    auto *surface = static_cast<NuxWindowSurface *>(user_data);
    gtk_gl_area_make_current(area);
    if (gtk_gl_area_get_error(area) != nullptr) {
        std::cerr << "[Unity-Nux] Erro ao tornar contexto GL atual em " << surface->name
                  << std::endl;
        return;
    }

    bool const ok = surface->engine.InitializeGL();
    std::cout << "[Unity-Nux] " << surface->name << " GtkGLArea realized (GL init: "
              << (ok ? "OK" : "FALHA") << ", GLES: " << (surface->engine.IsGLES2() ? "sim" : "nao")
              << ")" << std::endl;

    if (ok) {
        float const font_size = surface->is_launcher ? 12.0f : 14.0f;
        std::string const font_path = std::string(UNITY_RESOURCES_DIR) + "/Ubuntu-Regular.ttf";
        bool const font_ok = surface->engine.LoadFont(font_path, font_size);
        std::cout << "[Unity-Nux] " << surface->name << " Ubuntu-Regular.ttf (" << font_size
                  << "px): " << (font_ok ? "OK" : "FALHA") << std::endl;

        if (surface->panel_view) {
            surface->panel_view->LoadTextures(UNITY_RESOURCES_DIR);
        }
        if (surface->launcher_view) {
            surface->launcher_view->LoadTextures(UNITY_RESOURCES_DIR);
        }
    }
}

void OnUnrealize(GtkGLArea *area, gpointer user_data)
{
    auto *surface = static_cast<NuxWindowSurface *>(user_data);
    gtk_gl_area_make_current(area);
    if (gtk_gl_area_get_error(area) == nullptr) {
        if (surface->panel_view) {
            surface->panel_view->ReleaseTextures();
        }
        if (surface->launcher_view) {
            surface->launcher_view->ReleaseTextures();
        }
        surface->engine.ShutdownGL();
    }
}

void OnResize(GtkGLArea *area, gint width, gint height, gpointer user_data)
{
    auto *surface = static_cast<NuxWindowSurface *>(user_data);
    int const scale = gtk_widget_get_scale_factor(GTK_WIDGET(area));
    int const safe_scale = scale > 0 ? scale : 1;

    surface->logical_width = (width / safe_scale) > 0 ? (width / safe_scale) : 1;
    surface->logical_height = (height / safe_scale) > 0 ? (height / safe_scale) : 1;

    surface->engine.SetLogicalViewport(surface->logical_width, surface->logical_height, safe_scale);
    if (surface->panel_view) {
        surface->panel_view->Resize(surface->logical_width, surface->logical_height);
    } else if (surface->launcher_view) {
        surface->launcher_view->Resize(surface->logical_width, surface->logical_height);
    } else if (surface->nux_window) {
        surface->nux_window->SetGeometry(
            nux::Geometry(0, 0, surface->logical_width, surface->logical_height));
    }
}

gboolean OnRender(GtkGLArea *area, GdkGLContext * /*context*/, gpointer user_data)
{
    auto *surface = static_cast<NuxWindowSurface *>(user_data);

    int const w = gtk_widget_get_width(GTK_WIDGET(area));
    int const h = gtk_widget_get_height(GTK_WIDGET(area));
    int const scale = gtk_widget_get_scale_factor(GTK_WIDGET(area));
    int const safe_scale = scale > 0 ? scale : 1;

    surface->logical_width = w > 0 ? w : 1;
    surface->logical_height = h > 0 ? h : 1;

    surface->engine.SetLogicalViewport(surface->logical_width, surface->logical_height, safe_scale);
    surface->engine.Clear(0.0f, 0.0f, 0.0f, 0.0f);

    if (surface->panel_view) {
        surface->panel_view->Resize(surface->logical_width, surface->logical_height);
    }
    if (surface->launcher_view) {
        surface->launcher_view->Resize(surface->logical_width, surface->logical_height);
    }

    if (surface->nux_window) {
        surface->nux_window->SetGeometry(
            nux::Geometry(0, 0, surface->logical_width, surface->logical_height));
        surface->engine.BeginFrame();
        surface->nux_window->ProcessDraw(surface->engine, true);
        surface->engine.EndFrame();
    }

    if (!surface->first_frame_logged) {
        surface->first_frame_logged = true;
        GLenum const err = glGetError();
        std::cout << "[Unity-Nux] Primeiro frame renderizado: " << surface->name << " ("
                  << surface->logical_width << "x" << surface->logical_height
                  << ", scale=" << safe_scale << ", glError=0x" << std::hex << err << std::dec
                  << ")" << std::endl;
    }

    return TRUE;
}

void OnMotion(GtkEventControllerMotion * /*controller*/, double x, double y, gpointer user_data)
{
    auto *surface = static_cast<NuxWindowSurface *>(user_data);
    surface->engine.SetMousePosition(static_cast<float>(x), static_cast<float>(y));

    if (surface->launcher_view
        && surface->launcher_view->HandleMouseMove(static_cast<float>(x), static_cast<float>(y))) {
        gtk_gl_area_queue_render(GTK_GL_AREA(surface->gl_area));
    }
}

void OnLeave(GtkEventControllerMotion * /*controller*/, gpointer user_data)
{
    auto *surface = static_cast<NuxWindowSurface *>(user_data);
    if (surface->launcher_view && surface->launcher_view->HandleMouseLeave()) {
        gtk_gl_area_queue_render(GTK_GL_AREA(surface->gl_area));
    }
}

void OnClickPressed(GtkGestureClick * /*gesture*/, gint /*n_press*/, double x, double y,
                    gpointer user_data)
{
    auto *surface = static_cast<NuxWindowSurface *>(user_data);
    surface->engine.SetMousePosition(static_cast<float>(x), static_cast<float>(y));

    if (surface->launcher_view
        && surface->launcher_view->HandleMouseClick(static_cast<float>(x), static_cast<float>(y))) {
        gtk_gl_area_queue_render(GTK_GL_AREA(surface->gl_area));
    }
}

std::unique_ptr<NuxWindowSurface> CreateSurfaceWindow(std::string name,
                                                      std::unique_ptr<nux::BaseWindow> nux_window,
                                                      unity::panel::PanelView *panel_view,
                                                      unity::launcher::Launcher *launcher_view,
                                                      bool is_launcher)
{
    auto surface = std::make_unique<NuxWindowSurface>();
    surface->name = std::move(name);
    surface->nux_window = std::move(nux_window);
    surface->panel_view = panel_view;
    surface->launcher_view = launcher_view;
    surface->is_launcher = is_launcher;

    surface->window = gtk_window_new();
    gtk_window_set_title(GTK_WINDOW(surface->window), surface->name.c_str());
    gtk_window_set_decorated(GTK_WINDOW(surface->window), FALSE);

    gtk_layer_init_for_window(GTK_WINDOW(surface->window));
    gtk_layer_set_namespace(GTK_WINDOW(surface->window), surface->name.c_str());
    gtk_layer_set_layer(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_LAYER_TOP);
    gtk_layer_set_keyboard_mode(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);

    if (is_launcher) {
        gtk_layer_set_anchor(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
        gtk_layer_set_anchor(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_EDGE_TOP, TRUE);
        gtk_layer_set_anchor(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_EDGE_BOTTOM, TRUE);
        gtk_layer_set_margin(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_EDGE_TOP, kTopPanelHeight);
        gtk_layer_set_exclusive_zone(GTK_WINDOW(surface->window), kLauncherWidth);
        gtk_widget_set_size_request(surface->window, kLauncherWidth, 200);
    } else {
        gtk_layer_set_anchor(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_EDGE_TOP, TRUE);
        gtk_layer_set_anchor(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
        gtk_layer_set_anchor(GTK_WINDOW(surface->window), GTK_LAYER_SHELL_EDGE_RIGHT, TRUE);
        gtk_layer_set_exclusive_zone(GTK_WINDOW(surface->window), kTopPanelHeight);
        gtk_widget_set_size_request(surface->window, 200, kTopPanelHeight);
    }

    surface->gl_area = gtk_gl_area_new();
    gtk_gl_area_set_has_depth_buffer(GTK_GL_AREA(surface->gl_area), FALSE);
    gtk_gl_area_set_has_stencil_buffer(GTK_GL_AREA(surface->gl_area), FALSE);
    gtk_gl_area_set_auto_render(GTK_GL_AREA(surface->gl_area), FALSE);
    gtk_widget_set_hexpand(surface->gl_area, TRUE);
    gtk_widget_set_vexpand(surface->gl_area, TRUE);

    g_signal_connect(surface->gl_area, "realize", G_CALLBACK(OnRealize), surface.get());
    g_signal_connect(surface->gl_area, "unrealize", G_CALLBACK(OnUnrealize), surface.get());
    g_signal_connect(surface->gl_area, "resize", G_CALLBACK(OnResize), surface.get());
    g_signal_connect(surface->gl_area, "render", G_CALLBACK(OnRender), surface.get());

    auto *motion = gtk_event_controller_motion_new();
    g_signal_connect(motion, "motion", G_CALLBACK(OnMotion), surface.get());
    g_signal_connect(motion, "leave", G_CALLBACK(OnLeave), surface.get());
    gtk_widget_add_controller(surface->gl_area, motion);

    auto *click = gtk_gesture_click_new();
    g_signal_connect(click, "pressed", G_CALLBACK(OnClickPressed), surface.get());
    gtk_widget_add_controller(surface->gl_area, GTK_EVENT_CONTROLLER(click));

    gtk_window_set_child(GTK_WINDOW(surface->window), surface->gl_area);
    gtk_window_present(GTK_WINDOW(surface->window));
    gtk_gl_area_queue_render(GTK_GL_AREA(surface->gl_area));

    return surface;
}

gboolean OnClockTick(gpointer user_data)
{
    auto *top_panel = static_cast<NuxWindowSurface *>(user_data);
    if (top_panel && top_panel->gl_area) {
        gtk_gl_area_queue_render(GTK_GL_AREA(top_panel->gl_area));
    }
    return G_SOURCE_CONTINUE;
}

gboolean QuitLoopIdle(gpointer user_data)
{
    auto *loop = static_cast<GMainLoop *>(user_data);
    if (loop && g_main_loop_is_running(loop)) {
        g_main_loop_quit(loop);
    }
    return G_SOURCE_REMOVE;
}

} // namespace

NuxShellHost::~NuxShellHost() { Stop(); }

void NuxShellHost::Start(std::string const &wayland_display)
{
    if (running_.exchange(true)) {
        return;
    }

    stop_requested_.store(false);
    thread_ = std::thread(&NuxShellHost::Run, this, wayland_display);
}

void NuxShellHost::Stop()
{
    stop_requested_.store(true);

    if (GMainLoop *loop = loop_.load()) {
        g_idle_add(QuitLoopIdle, loop);
    }

    if (thread_.joinable()) {
        thread_.join();
    }

    loop_.store(nullptr);
    running_.store(false);
}

void NuxShellHost::Run(std::string wayland_display)
{
    setenv("GDK_BACKEND", "wayland", 1);
    if (!wayland_display.empty()) {
        setenv("WAYLAND_DISPLAY", wayland_display.c_str(), 1);
    }

    std::cout << "[Unity-Nux] Inicializando GTK4 (WAYLAND_DISPLAY=" << wayland_display << ")..."
              << std::endl;

    if (!gtk_init_check()) {
        std::cerr << "[Unity-Nux] Falha ao inicializar GTK4." << std::endl;
        running_.store(false);
        return;
    }

    std::cout << "[Unity-Nux] GTK4 inicializado. gtk4-layer-shell suportado: "
              << (gtk_layer_is_supported() ? "SIM" : "NAO") << std::endl;

    if (stop_requested_.load()) {
        running_.store(false);
        return;
    }

    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_string(css, "window { background-color: transparent; }");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);

    GMainLoop *loop = g_main_loop_new(nullptr, FALSE);
    loop_.store(loop);

    nux::ColorLayer transparent_bg(nux::RGBA(0.0f, 0.0f, 0.0f, 0.0f), true);

    // Real Unity panel::PanelView hosted inside unity::MockableBaseWindow
    auto panel_window = std::make_unique<unity::MockableBaseWindow>("UnityPanel");
    panel_window->SetBackgroundLayer(&transparent_bg);
    auto *panel_layout = new nux::Layout();
    panel_window->SetLayout(panel_layout);
    auto *panel_view = new unity::panel::PanelView(panel_window.get());
    panel_layout->AddView(panel_view);
    panel_window->ShowWindow(true);

    // Real Unity launcher::Launcher + LauncherModel + Options hosted inside MockableBaseWindow
    auto launcher_window = std::make_unique<unity::MockableBaseWindow>("UnityLauncher");
    launcher_window->SetBackgroundLayer(&transparent_bg);
    auto *launcher_layout = new nux::Layout();
    launcher_window->SetLayout(launcher_layout);

    auto launcher_options = std::make_shared<unity::launcher::Options>();
    auto launcher_model = std::make_shared<unity::launcher::LauncherModel>();

    launcher_model->AddIcon(std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::HOME, "Dash (BFB)", "",
        nux::RGBA(0.91f, 0.33f, 0.13f, 1.0f), unity::launcher::LauncherIcon::Position::BEGIN, 0));

    auto files_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Files", "Files",
        nux::RGBA(0.86f, 0.56f, 0.24f, 0.92f), unity::launcher::LauncherIcon::Position::FLOATING, 1);
    files_icon->SetIconPath("/usr/share/icons/AdwaitaLegacy/48x48/legacy/system-file-manager.png");
    files_icon->SetRunning(true);
    launcher_model->AddIcon(files_icon);

    auto term_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::APPLICATION, "Terminal", "Term",
        nux::RGBA(0.28f, 0.09f, 0.22f, 0.95f), unity::launcher::LauncherIcon::Position::FLOATING, 2);
    term_icon->SetIconPath("/usr/share/icons/AdwaitaLegacy/48x48/legacy/utilities-terminal.png");
    term_icon->SetRunning(true);
    term_icon->SetActive(true);
    launcher_model->AddIcon(term_icon);

    auto settings_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Settings", "Cfg",
        nux::RGBA(0.42f, 0.45f, 0.50f, 0.92f), unity::launcher::LauncherIcon::Position::FLOATING, 3);
    settings_icon->SetIconPath("/usr/share/icons/AdwaitaLegacy/48x48/legacy/preferences-system.png");
    launcher_model->AddIcon(settings_icon);

    auto trash_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::TRASH, "Trash", "Trash",
        nux::RGBA(0.32f, 0.31f, 0.34f, 0.90f), unity::launcher::LauncherIcon::Position::END, 100);
    trash_icon->SetIconPath("/usr/share/icons/AdwaitaLegacy/48x48/places/user-trash.png");
    launcher_model->AddIcon(trash_icon);

    auto *launcher_view = new unity::launcher::Launcher(launcher_window.get());
    launcher_view->SetOptions(launcher_options);
    launcher_view->SetModel(launcher_model);
    launcher_layout->AddView(launcher_view);
    launcher_window->ShowWindow(true);

    auto top_panel = CreateSurfaceWindow(
        "UnityTopPanel", std::move(panel_window), panel_view, nullptr, false);
    auto launcher = CreateSurfaceWindow(
        "UnityLauncher", std::move(launcher_window), nullptr, launcher_view, true);

    // Wire BFB click directly to toggle PanelView overlay mode
    launcher_view->bfb_clicked.connect([top_panel_ptr = top_panel.get()]() {
        if (top_panel_ptr && top_panel_ptr->panel_view) {
            bool const next_state = !top_panel_ptr->panel_view->InOverlayMode();
            top_panel_ptr->panel_view->SetOverlayOpen(next_state, 960);
            if (top_panel_ptr->gl_area) {
                gtk_gl_area_queue_render(GTK_GL_AREA(top_panel_ptr->gl_area));
            }
        }
    });

    guint const clock_timer_id = g_timeout_add_seconds(1, OnClockTick, top_panel.get());

    if (stop_requested_.load()) {
        g_idle_add(QuitLoopIdle, loop);
    }

    g_main_loop_run(loop);

    g_source_remove(clock_timer_id);

    if (launcher && launcher->window) {
        gtk_window_destroy(GTK_WINDOW(launcher->window));
        launcher->window = nullptr;
    }
    if (top_panel && top_panel->window) {
        gtk_window_destroy(GTK_WINDOW(top_panel->window));
        top_panel->window = nullptr;
    }

    loop_.store(nullptr);
    g_main_loop_unref(loop);
    running_.store(false);
}
