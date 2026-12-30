#pragma once

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

#ifndef UNITY_SHADERS_DIR
#define UNITY_SHADERS_DIR "shaders"
#endif

namespace nux {

inline std::string LoadShaderSource(std::string_view relative_path) {
    std::string const full_path = std::string(UNITY_SHADERS_DIR) + "/" + std::string(relative_path);
    std::ifstream file(full_path);
    if (!file) {
        std::cerr << "[Unity-Shader] Failed to open shader file: " << full_path << std::endl;
        return {};
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

inline std::string LoadShaderTemplate(std::string_view relative_path, std::string_view ext,
                                      std::string_view frag) {
    std::string src = LoadShaderSource(relative_path);
    if (src.empty()) {
        return {};
    }
    auto replace_token = [&src](std::string_view token, std::string_view value) {
        if (auto pos = src.find(token); pos != std::string::npos) {
            src.replace(pos, token.size(), value);
        }
    };
    replace_token("@EXTENSION@", ext);
    replace_token("@FRAGMENT@", frag);
    return src;
}

}  // namespace nux
