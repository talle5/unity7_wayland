cmake_minimum_required(VERSION 3.15)
project(unity VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

find_package(PkgConfig REQUIRED)
pkg_check_modules(DEPS REQUIRED wayland-client wayland-egl egl glesv2)

# O segredo da limpeza: Só o .cpp.
# Como o .cpp faz #include do .c e do .h, o compilador trata de tudo.
add_executable(unity_shell nux_client.cpp)

target_link_libraries(unity_shell PRIVATE ${DEPS_LIBRARIES})
target_include_directories(unity_shell PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${DEPS_INCLUDE_DIRS})