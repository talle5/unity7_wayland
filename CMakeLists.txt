cmake_minimum_required(VERSION 3.20)
project(unity-shell-wayland LANGUAGES C CXX VERSION 4.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
find_package(OpenGL REQUIRED)

pkg_check_modules(MIRAL REQUIRED miral)
pkg_check_modules(XKBCOMMON REQUIRED IMPORTED_TARGET xkbcommon)
pkg_check_modules(WAYLAND_PROTOCOLS REQUIRED wayland-protocols)
find_program(WAYLAND_SCANNER wayland-scanner REQUIRED)
pkg_get_variable(WAYLAND_PROTOCOLS_DIR wayland-protocols pkgdatadir)

pkg_check_modules(NUX_CORE_DEPS REQUIRED IMPORTED_TARGET glib-2.0)
pkg_check_modules(NUX_GFX_DEPS REQUIRED IMPORTED_TARGET
    glib-2.0 epoxy lunasvg wayland-client wayland-egl egl
)
pkg_check_modules(NUX_DEPS REQUIRED IMPORTED_TARGET glib-2.0)
pkg_check_modules(PCRE2 REQUIRED IMPORTED_TARGET libpcre2-8)

# ==============================================================================
# Wayland Client Protocol Code Generation
# ==============================================================================
set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${GENERATED_DIR})

set(XDG_SHELL_XML ${WAYLAND_PROTOCOLS_DIR}/stable/xdg-shell/xdg-shell.xml)
set(XDG_SHELL_HEADER ${GENERATED_DIR}/xdg-shell-client-protocol.h)
set(XDG_SHELL_CODE ${GENERATED_DIR}/xdg-shell-protocol.c)

add_custom_command(
    OUTPUT ${XDG_SHELL_HEADER}
    COMMAND ${WAYLAND_SCANNER} client-header ${XDG_SHELL_XML} ${XDG_SHELL_HEADER}
    DEPENDS ${XDG_SHELL_XML}
    VERBATIM
)
add_custom_command(
    OUTPUT ${XDG_SHELL_CODE}
    COMMAND ${WAYLAND_SCANNER} private-code ${XDG_SHELL_XML} ${XDG_SHELL_CODE}
    DEPENDS ${XDG_SHELL_XML}
    VERBATIM
)

set(LAYER_SHELL_XML ${CMAKE_CURRENT_SOURCE_DIR}/protocols/wlr-layer-shell-unstable-v1.xml)
set(LAYER_SHELL_HEADER ${GENERATED_DIR}/wlr-layer-shell-unstable-v1-client-protocol.h)
set(LAYER_SHELL_CODE ${GENERATED_DIR}/wlr-layer-shell-unstable-v1-protocol.c)

add_custom_command(
    OUTPUT ${LAYER_SHELL_HEADER}
    COMMAND ${WAYLAND_SCANNER} client-header ${LAYER_SHELL_XML} ${LAYER_SHELL_HEADER}
    DEPENDS ${LAYER_SHELL_XML}
    VERBATIM
)
add_custom_command(
    OUTPUT ${LAYER_SHELL_CODE}
    COMMAND ${WAYLAND_SCANNER} private-code ${LAYER_SHELL_XML} ${LAYER_SHELL_CODE}
    DEPENDS ${LAYER_SHELL_XML}
    VERBATIM
)

# ==============================================================================
# Nux Libraries (root NuxCore / NuxGraphics / Nux)
# ==============================================================================
file(GLOB_RECURSE NUX_CORE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/NuxCore/*.cpp)
list(FILTER NUX_CORE_SOURCES EXCLUDE REGEX "/(FileManager/NFileManagerWindows|SystemWindows|ThreadWin|Win32Dialogs/|Plugin/|Character/NAscii|Character/NUnicodeGNU)\\.cpp$")

file(GLOB_RECURSE NUX_GFX_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/NuxGraphics/*.cpp)
list(FILTER NUX_GFX_SOURCES EXCLUDE REGEX "/(GraphicsDisplayWin|FreetypeFont|GdiImageLoader|IOpenGLCgShader|GestureEvent)\\.cpp$")

set(NUX_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/Area.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/InputArea.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/View.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/BaseWindow.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/Layout.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/LinearLayout.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/PaintLayer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/WidgetMetrics.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux/Utils.cpp
)

add_library(nux-core SHARED ${NUX_CORE_SOURCES})
add_library(nux-graphics SHARED ${NUX_GFX_SOURCES})
add_library(nux SHARED ${NUX_SOURCES})

foreach(TARGET nux-core nux-graphics nux)
    target_compile_options(${TARGET} PRIVATE -fno-permissive)
    target_compile_definitions(${TARGET} PUBLIC NO_X11 NUX_OPENGLES_20)
endforeach()

target_compile_definitions(nux-core PRIVATE
    PREFIX="${CMAKE_INSTALL_PREFIX}"
    LIBDIR="${CMAKE_INSTALL_FULL_LIBDIR}"
    DATADIR="${CMAKE_INSTALL_FULL_DATADIR}"
    G_LOG_DOMAIN="NuxCore"
)
target_compile_definitions(nux-graphics PRIVATE
    PREFIX="${CMAKE_INSTALL_PREFIX}"
    LIBDIR="${CMAKE_INSTALL_FULL_LIBDIR}"
    DATADIR="${CMAKE_INSTALL_FULL_DATADIR}"
    PKGDATADIR="${CMAKE_INSTALL_FULL_DATADIR}/${PROJECT_NAME}"
    G_LOG_DOMAIN="NuxGraphics"
)
target_compile_definitions(nux PRIVATE
    PREFIX="${CMAKE_INSTALL_PREFIX}"
    LIBDIR="${CMAKE_INSTALL_FULL_LIBDIR}"
    DATADIR="${CMAKE_INSTALL_FULL_DATADIR}"
    PKGDATADIR="${CMAKE_INSTALL_FULL_DATADIR}/${PROJECT_NAME}"
    G_LOG_DOMAIN="Nux"
)

target_include_directories(nux-core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/NuxCore
)
target_include_directories(nux-graphics PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/NuxCore
    ${CMAKE_CURRENT_SOURCE_DIR}/NuxGraphics
)
target_include_directories(nux PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux
    ${CMAKE_CURRENT_SOURCE_DIR}/NuxCore
    ${CMAKE_CURRENT_SOURCE_DIR}/NuxGraphics
)

target_link_libraries(nux-core PUBLIC PkgConfig::NUX_CORE_DEPS pthread)
target_link_libraries(nux-graphics PUBLIC nux-core PkgConfig::NUX_GFX_DEPS OpenGL::GL)
target_link_libraries(nux PUBLIC nux-core nux-graphics PkgConfig::NUX_DEPS)
target_link_libraries(nux PRIVATE PkgConfig::PCRE2)

# ==============================================================================
# Unity Shell (Mir compositor + internal Wayland/EGL client + Nux)
# ==============================================================================
add_executable(unity_shell
    main.cpp
    UnityWindowManager.cpp
    NuxShellHost.cpp
    panel/PanelView.cpp
    launcher/LauncherOptions.cpp
    launcher/LauncherModel.cpp
    launcher/Launcher.cpp
    dash/DashView.cpp
    ${XDG_SHELL_CODE}
    ${LAYER_SHELL_CODE}
    ${XDG_SHELL_HEADER}
    ${LAYER_SHELL_HEADER}
)

target_include_directories(unity_shell PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GENERATED_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Nux
    ${CMAKE_CURRENT_SOURCE_DIR}/NuxCore
    ${CMAKE_CURRENT_SOURCE_DIR}/NuxGraphics
    ${CMAKE_CURRENT_SOURCE_DIR}/launcher
    ${CMAKE_CURRENT_SOURCE_DIR}/panel
    ${CMAKE_CURRENT_SOURCE_DIR}/dash
    ${CMAKE_CURRENT_SOURCE_DIR}/switcher
    ${CMAKE_CURRENT_SOURCE_DIR}/unity-shared
    ${CMAKE_CURRENT_SOURCE_DIR}/UnityCore
    ${MIRAL_INCLUDE_DIRS}
)

target_link_libraries(unity_shell PRIVATE
    nux
    nux-graphics
    nux-core
    ${MIRAL_LIBRARIES}
    PkgConfig::XKBCOMMON
    pthread
    dl
)

target_compile_definitions(unity_shell PRIVATE
    GETTEXT_PACKAGE="unity"
    PKGDATADIR="/usr/share/unity"
    UNITY_RESOURCES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources"
)

target_compile_options(unity_shell PRIVATE
    -Wno-deprecated-declarations
    ${MIRAL_CFLAGS_OTHER}
)
