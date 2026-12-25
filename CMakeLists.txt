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
pkg_check_modules(MIRPLATFORM REQUIRED mirplatform glesv2)
pkg_check_modules(XKBCOMMON REQUIRED IMPORTED_TARGET xkbcommon)
pkg_check_modules(WAYLAND_PROTOCOLS REQUIRED wayland-protocols)
find_program(WAYLAND_SCANNER wayland-scanner REQUIRED)
pkg_get_variable(WAYLAND_PROTOCOLS_DIR wayland-protocols pkgdatadir)

pkg_check_modules(NUX_GFX_DEPS REQUIRED IMPORTED_TARGET
    epoxy lunasvg wayland-client wayland-egl egl
)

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
# Nux Libraries (src/nux/{core, graphics, ui})
# ==============================================================================
set(NUX_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/nux)

file(GLOB_RECURSE NUX_CORE_SOURCES CONFIGURE_DEPENDS ${NUX_DIR}/core/*.cpp)
file(GLOB_RECURSE NUX_GFX_SOURCES CONFIGURE_DEPENDS ${NUX_DIR}/graphics/*.cpp)
list(APPEND NUX_GFX_SOURCES ${NUX_DIR}/third_party/StbImpl.cpp)

set(NUX_SOURCES
    ${NUX_DIR}/ui/core/Area.cpp
    ${NUX_DIR}/ui/core/InputArea.cpp
    ${NUX_DIR}/ui/core/View.cpp
    ${NUX_DIR}/ui/core/BaseWindow.cpp
    ${NUX_DIR}/ui/core/PaintLayer.cpp
    ${NUX_DIR}/ui/layout/Layout.cpp
    ${NUX_DIR}/ui/layout/LinearLayout.cpp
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
)
target_compile_definitions(nux-graphics PRIVATE
    PREFIX="${CMAKE_INSTALL_PREFIX}"
    LIBDIR="${CMAKE_INSTALL_FULL_LIBDIR}"
    DATADIR="${CMAKE_INSTALL_FULL_DATADIR}"
    PKGDATADIR="${CMAKE_INSTALL_FULL_DATADIR}/${PROJECT_NAME}"
)
target_compile_definitions(nux PRIVATE
    PREFIX="${CMAKE_INSTALL_PREFIX}"
    LIBDIR="${CMAKE_INSTALL_FULL_LIBDIR}"
    DATADIR="${CMAKE_INSTALL_FULL_DATADIR}"
    PKGDATADIR="${CMAKE_INSTALL_FULL_DATADIR}/${PROJECT_NAME}"
)

target_include_directories(nux-core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${NUX_DIR}/core
)
target_include_directories(nux-graphics PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${NUX_DIR}/core
    ${NUX_DIR}/graphics
    ${NUX_DIR}/third_party
)
target_include_directories(nux PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${NUX_DIR}/core
    ${NUX_DIR}/graphics
    ${NUX_DIR}/third_party
    ${NUX_DIR}/ui/core
    ${NUX_DIR}/ui/layout
)

target_link_libraries(nux-core PUBLIC pthread)
target_link_libraries(nux-graphics PUBLIC nux-core PkgConfig::NUX_GFX_DEPS OpenGL::GL)
target_link_libraries(nux PUBLIC nux-core nux-graphics)

# ==============================================================================
# Unity Shell (Mir compositor + internal Wayland/EGL client + Nux)
# ==============================================================================
add_executable(unity_shell
    src/main.cpp
    src/compositor/UnityBlurRenderer.cpp
    src/compositor/UnityWindowManager.cpp
    src/shell/NuxShellHost.cpp
    src/shell/ShellWayland.cpp
    src/shell/ShellRender.cpp
    src/shell/ShellDesktopSync.cpp
    src/shell/shared/WallpaperView.cpp
    src/shell/shared/WindowButtons.cpp
    src/shell/launcher/LauncherModel.cpp
    src/shell/launcher/Launcher.cpp
    src/shell/launcher/QuicklistView.cpp
    src/shell/dash/DashView.cpp
    src/shell/switcher/SwitcherModel.cpp
    src/shell/switcher/SwitcherView.cpp
    src/shell/switcher/SwitcherController.cpp
    ${XDG_SHELL_CODE}
    ${LAYER_SHELL_CODE}
    ${XDG_SHELL_HEADER}
    ${LAYER_SHELL_HEADER}
)

target_include_directories(unity_shell PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/compositor
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/launcher
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/panel
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/dash
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/switcher
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/shared
    ${GENERATED_DIR}
    ${NUX_DIR}/core
    ${NUX_DIR}/graphics
    ${NUX_DIR}/third_party
    ${NUX_DIR}/ui/core
    ${NUX_DIR}/ui/layout
    ${MIRAL_INCLUDE_DIRS}
    ${MIRPLATFORM_INCLUDE_DIRS}
)

target_link_libraries(unity_shell PRIVATE
    nux
    nux-graphics
    nux-core
    ${MIRAL_LIBRARIES}
    ${MIRPLATFORM_LIBRARIES}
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
