cmake_minimum_required(VERSION 3.10)
project(UnityShellPlugin)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Encontra o Wayfire e as suas dependências no sistema
find_package(PkgConfig REQUIRED)
pkg_check_modules(WAYFIRE REQUIRED wayfire)
find_package(glm REQUIRED) # Usar find_package para a GLM (pacote nativo do CMake)

# 2. Criamos a biblioteca do plugin
# No seu CMakeLists.txt, atualize a linha do add_library:
add_library(unity_shell SHARED 
    UnityPlugin.cpp 
    Nux/Area.cpp 
    Nux/View.cpp 
    Nux/InputArea.cpp      # Necessário pois View herda de InputArea
    Nux/Layout.cpp         # Necessário pois View usa Layout para posicionar elementos
    Nux/WidgetMetrics.cpp  # Necessário para cálculos de tamanho do Area
    Nux/BaseWindow.cpp
)


# 3. Configuramos os diretórios de include (incluindo GLM agora)
target_include_directories(unity_shell PRIVATE 
    ${WAYFIRE_INCLUDE_DIRS} 
    ${CMAKE_SOURCE_DIR}
)

# GLM geralmente fornece um alvo (target) ou variáveis.
# Como é header-only no seu sistema, apenas incluimos o caminho do wayfire e o GLM via link (que adiciona o include path).
target_link_libraries(unity_shell PRIVATE glm::glm) 

target_compile_options(unity_shell PRIVATE 
    ${WAYFIRE_CFLAGS}
)

set_target_properties(unity_shell PROPERTIES PREFIX "")
