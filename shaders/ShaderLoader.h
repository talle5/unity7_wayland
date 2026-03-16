#ifndef UNITY_SHELL_WAYLAND_SHADERLOADER_H
#define UNITY_SHELL_WAYLAND_SHADERLOADER_H
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

namespace unity::utils {

    inline std::string LoadShaderFromFile(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "[Erro] Falha ao abrir o ficheiro de shader: " << filepath << std::endl;
            return "";
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

} // namespace unity::utils
#endif //UNITY_SHELL_WAYLAND_SHADERLOADER_H
