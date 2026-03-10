cmake_minimum_required(VERSION 3.15)
project(unity-mutter-wayland CXX)

# 1. Padrões de C++ e Flags
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. Encontrar Dependências (O segredo da fusão)
find_package(PkgConfig REQUIRED)

# Precisamos do Mutter (libmutter-12, 13 ou 14 dependendo da tua versão "congelada")
# E do GTK4 para os Render Nodes (GSK)
pkg_check_modules(MUTTER REQUIRED libmutter-18) # Ajusta a versão aqui
pkg_check_modules(GTK4 REQUIRED gtk4)
pkg_check_modules(GLIB REQUIRED glib-2.0 gobject-2.0)
pkg_check_modules(GDK_PIXBUF REQUIRED gdk-pixbuf-2.0)

# 3. Incluir diretórios
include_directories(
        ${CMAKE_SOURCE_DIR}
        ${MUTTER_INCLUDE_DIRS}
        ${GTK4_INCLUDE_DIRS}
        ${GLIB_INCLUDE_DIRS}
        ${GDK_PIXBUF_INCLUDE_DIRS}
        "Nux" # Onde guardaste os teus stubs/limpeza
)

# 4. Coletar os ficheiros do Unity que já compilaste
# (Certifica-te de que os caminhos estão corretos)
set(UNITY_SOURCES
        "launcher/LauncherModel.cpp"
        "launcher/AbstractLauncherIcon.cpp"
#        "unity-shared/Introspectable.cpp"
        # Adiciona aqui outros .cpp que limpaste
)

# 5. O Executável Principal (A fusão)
add_executable(nux_wayland
        main.cpp
        ${UNITY_SOURCES}
)

# 6. Linkagem de Bibliotecas
target_link_libraries(nux_wayland
        ${MUTTER_LIBRARIES}
        ${GTK4_LIBRARIES}
        ${GLIB_LIBRARIES}
        ${GDK_PIXBUF_LIBRARIES}
        pthread
)

# 7. Flags de Compilação para evitar avisos de APIs deprecadas do Mutter
add_definitions(-DGLIB_VERSION_MIN_REQUIRED=GLIB_VERSION_2_76)
add_definitions(-DMUTTER_API_VERSION="18") # Deve bater com o pkg_check

# Forçar o include do teu Nux.h de limpeza se ainda for necessário
add_compile_options(-include ${CMAKE_SOURCE_DIR}/Nux/Nux.h)