cmake_minimum_required(VERSION 3.20)
project(unity-shell-wayland LANGUAGES C CXX VERSION 4.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
find_package(OpenGL REQUIRED)

set(LOCAL_MIR_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/mir/install")
if(EXISTS "${LOCAL_MIR_PREFIX}/lib64/pkgconfig/miral.pc")
    set(ENV{PKG_CONFIG_PATH} "${LOCAL_MIR_PREFIX}/lib64/pkgconfig:$ENV{PKG_CONFIG_PATH}")
    set(LOCAL_MIR_LIBDIR "${LOCAL_MIR_PREFIX}/lib64")
    message(STATUS "Using local minimal Mir from ${LOCAL_MIR_PREFIX}")
endif()

pkg_check_modules(MIRAL REQUIRED miral)
pkg_check_modules(MIRPLATFORM REQUIRED mirplatform glesv2)
pkg_check_modules(XKBCOMMON REQUIRED IMPORTED_TARGET xkbcommon)
pkg_check_modules(WAYLAND_CURSOR REQUIRED IMPORTED_TARGET wayland-cursor)
pkg_check_modules(SYSTEMD REQUIRED IMPORTED_TARGET libsystemd)
pkg_check_modules(WAYLAND_PROTOCOLS REQUIRED wayland-protocols)
find_program(WAYLAND_SCANNER wayland-scanner REQUIRED)
pkg_get_variable(WAYLAND_PROTOCOLS_DIR wayland-protocols pkgdatadir)

pkg_check_modules(NUX_GFX_DEPS REQUIRED IMPORTED_TARGET
    glesv2 freetype2 lunasvg wayland-client wayland-egl egl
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
# Graphics Engine (src/gfx + src/third_party)
# ==============================================================================
add_library(unity-gfx STATIC
    src/gfx/GraphicsEngine.cpp
    src/gfx/TextureManager.cpp
    src/third_party/StbImpl.cpp
)

target_compile_options(unity-gfx PRIVATE
    -fno-permissive
    -ffunction-sections
    -fdata-sections
)
target_compile_definitions(unity-gfx PUBLIC
    NO_X11
    NUX_OPENGLES_20
    UNITY_SHADERS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders"
)
target_compile_definitions(unity-gfx PRIVATE
    PREFIX="${CMAKE_INSTALL_PREFIX}"
    LIBDIR="${CMAKE_INSTALL_FULL_LIBDIR}"
    DATADIR="${CMAKE_INSTALL_FULL_DATADIR}"
    PKGDATADIR="${CMAKE_INSTALL_FULL_DATADIR}/${PROJECT_NAME}"
)

target_include_directories(unity-gfx PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gfx
    ${CMAKE_CURRENT_SOURCE_DIR}/src/third_party
)

target_link_libraries(unity-gfx PUBLIC PkgConfig::NUX_GFX_DEPS pthread)

# ==============================================================================
# Unity Shell (Mir compositor + internal Wayland/EGL client)
# ==============================================================================
add_executable(unity_shell
    src/main.cpp
    src/compositor/BlurRenderer.cpp
    src/compositor/DualKawasePass.cpp
    src/compositor/SsdRenderer.cpp
    src/compositor/SurfaceRenderer.cpp
    src/compositor/WindowManager.cpp
    src/compositor/WindowManagerBridge.cpp
    src/compositor/WindowPlacement.cpp
    src/compositor/WindowDecorations.cpp
    src/shell/ShellHost.cpp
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
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gfx
    ${CMAKE_CURRENT_SOURCE_DIR}/src/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/launcher
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/panel
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/dash
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/switcher
    ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/shared
    ${GENERATED_DIR}
    ${MIRAL_INCLUDE_DIRS}
    ${MIRPLATFORM_INCLUDE_DIRS}
)

set(LOCAL_MIR_STATIC_DIR "${LOCAL_MIR_PREFIX}/lib-static")
if(LOCAL_MIR_LIBDIR AND EXISTS "${LOCAL_MIR_STATIC_DIR}/libmiral.a")
    message(STATUS "Linking miral, mirserver, and mirwayland statically from ${LOCAL_MIR_STATIC_DIR}")
    target_link_libraries(unity_shell PRIVATE
        unity-gfx
        "-Wl,--start-group"
        "${LOCAL_MIR_STATIC_DIR}/libmiral.a"
        "${LOCAL_MIR_STATIC_DIR}/libmiral-internal.a"
        "${LOCAL_MIR_STATIC_DIR}/libprotocols.a"
        "${LOCAL_MIR_STATIC_DIR}/libmirserver.a"
        "${LOCAL_MIR_STATIC_DIR}/libmirwayland.a"
        "${LOCAL_MIR_STATIC_DIR}/libmirwayland_rs-cxxbridge.a"
        "${LOCAL_MIR_STATIC_DIR}/libwayland_rs.a"
        "-Wl,--end-group"
        mirplatform
        mircommon
        mircore
        gio-2.0
        gobject-2.0
        glib-2.0
        wayland-server
        uuid
        yaml-cpp
        drm
        boost_iostreams
        boost_program_options
        boost_container
        boost_random
        boost_regex
        PkgConfig::XKBCOMMON
        PkgConfig::WAYLAND_CURSOR
        PkgConfig::SYSTEMD
        pthread
        dl
    )
    target_link_directories(unity_shell PRIVATE "${LOCAL_MIR_LIBDIR}")
    target_link_options(unity_shell PRIVATE
        -Wl,--disable-new-dtags
        -Wl,--export-dynamic
        -Wl,--gc-sections
        -Wl,--as-needed
    )
    set_target_properties(unity_shell PROPERTIES
        BUILD_RPATH "${LOCAL_MIR_LIBDIR}"
        INSTALL_RPATH "${LOCAL_MIR_LIBDIR}"
    )
else()
    target_link_libraries(unity_shell PRIVATE
        unity-gfx
        ${MIRAL_LIBRARIES}
        ${MIRPLATFORM_LIBRARIES}
        PkgConfig::XKBCOMMON
        PkgConfig::WAYLAND_CURSOR
        PkgConfig::SYSTEMD
        pthread
        dl
    )

    target_link_options(unity_shell PRIVATE
        -Wl,--gc-sections
        -Wl,--as-needed
    )
    if(LOCAL_MIR_LIBDIR)
        target_link_directories(unity_shell PRIVATE "${LOCAL_MIR_LIBDIR}")
        target_link_options(unity_shell PRIVATE -Wl,--disable-new-dtags)
        set_target_properties(unity_shell PROPERTIES
            BUILD_RPATH "${LOCAL_MIR_LIBDIR}"
            INSTALL_RPATH "${LOCAL_MIR_LIBDIR}"
        )
    endif()
endif()

target_compile_definitions(unity_shell PRIVATE
    GETTEXT_PACKAGE="unity"
    PKGDATADIR="/usr/share/unity"
    UNITY_RESOURCES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources"
)

target_compile_options(unity_shell PRIVATE
    -Wno-deprecated-declarations
    -ffunction-sections
    -fdata-sections
    ${MIRAL_CFLAGS_OTHER}
)
