cmake_minimum_required(VERSION 3.10)
project(unity-shell-wayland)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Localizar Dependências do Sistema
find_package(PkgConfig REQUIRED)

# Dependências para Wayland e Renderização
pkg_check_modules(WAYLAND REQUIRED wayland-client wayland-egl wayland-cursor)
pkg_check_modules(EGL REQUIRED egl)
pkg_check_modules(GLES REQUIRED glesv2) # Conforme o seu GraphicsEngine.h

# Dependências originais do Unity que o Launcher ainda usa
pkg_check_modules(GDK3 REQUIRED gdk-3.0)
pkg_check_modules(GLIB REQUIRED glib-2.0 gobject-2.0)
pkg_check_modules(CAIRO REQUIRED cairo)
pkg_check_modules(SIGC REQUIRED sigc++-2.0)
pkg_check_modules(AYATANA_INDICATOR REQUIRED ayatana-indicator3-0.4)
# pkg_check_modules(AYATANA_IDD REQUIRED ayatana-ido3-0.4)

# 2. Protocolo Layer Shell (Gerado pelo wayland-scanner)
# Assumindo que você já gerou os arquivos .c e .h na pasta raiz
set(PROTOCOLS_SRC
    wlr-layer-shell-unstable-v1-protocol.c
)

# 3. Incluir diretórios de cabeçalho
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/launcher
    ${CMAKE_CURRENT_SOURCE_DIR}/unity-shared
    ${CMAKE_CURRENT_SOURCE_DIR}/UnityCore
    ${WAYLAND_INCLUDE_DIRS}
    ${EGL_INCLUDE_DIRS}
    ${GLES_INCLUDE_DIRS}
    ${GDK3_INCLUDE_DIRS}
    ${GLIB_INCLUDE_DIRS}
    ${CAIRO_INCLUDE_DIRS}
    ${SIGC_INCLUDE_DIRS}
    ${AYATANA_INDICATOR_INCLUDE_DIRS}
    ${AYATANA_IDD_INCLUDE_DIRS}
)

# 4. Listar arquivos do Launcher (A lista que você deu)
file(GLOB LAUNCHER_SOURCES
    "launcher/*.cpp"
)

add_compile_definitions(GETTEXT_PACKAGE="unity")
add_compile_definitions(PKGDATADIR="/usr/share/unity")

# 5. O Executável Principal
add_executable(unity_shell 
    nux_client.cpp
    launcher/LauncherOptions.cpp
    launcher/LauncherModel.cpp
    unity-shared/UBusServer.cpp
    unity-shared/UBusWrapper.cpp
    unity-shared/IconTextureSource.cpp
    UnityCore/GLibSignal.cpp
    UnityCore/GLibSource.cpp
    UnityCore/GLibWrapper.cpp
    UnityCore/Variant.cpp
    UnityCore/DesktopUtilities.cpp
    Nux/View.cpp
    Nux/Area.cpp
    Nux/InputArea.cpp
    Nux/Layout.cpp
    Nux/BaseWindow.cpp
    Nux/WidgetMetrics.cpp
    Nux/PaintLayer.cpp
    stb_impl.cpp
    UnityShell.h
)

# 6. Linkar Bibliotecas
target_link_libraries(unity_shell
    ${WAYLAND_LIBRARIES}
    ${EGL_LIBRARIES}
    ${GLES_LIBRARIES}
    ${GDK3_LIBRARIES}
    ${GLIB_LIBRARIES}
    ${CAIRO_LIBRARIES}
    ${SIGC_LIBRARIES}
    ${AYATANA_INDICATOR_LIBRARIES}
    ${AYATANA_IDD_LIBRARIES}
    pthread
    dl
)

# 7. Flags de Compilação para evitar avisos de legado
target_compile_options(unity_shell PRIVATE -Wno-deprecated-declarations)