

#ifndef FILEPATH_H
#define FILEPATH_H

#include <sys/stat.h>

#include <string>
#include <vector>

namespace nux {

class FilePath {
public:
    std::string GetFile(const char* filename) const {
        if (!filename)
            return "";
        std::string s_filename(filename);

        struct stat buffer;
        if (stat(s_filename.c_str(), &buffer) == 0)
            return s_filename;

        return s_filename;
    }

    void AddSearchPath(const std::string& path) {
        m_SearchPath.push_back(path);
    }

    void AddSearchPath(const std::vector<std::string>& paths) {
        for (const auto& p : paths) {
            m_SearchPath.push_back(p);
        }
    }

private:
    std::vector<std::string> m_SearchPath;
};

}  // namespace nux

#endif
