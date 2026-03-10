

#ifndef NUXGRAPHICSRESOURCES_H
#define NUXGRAPHICSRESOURCES_H

#include "../NuxCore/FilePath.h"
#include "../NuxCore/NuxCore.h"
#include "../NuxCore/Object.h"
#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem;

class FontTexture;
class NResourceCache;

namespace nux
{
class NuxGraphicsResources : public GlobalObject<NuxGraphicsResources>
{

    public:
    void InitializeResources()
    {

        const fs::path base = "@CMAKE_INSTALL_PREFIX@/share/nux";

        m_ResourcePathLocation.AddSearchPath(base);
        m_ResourcePathLocation.AddSearchPath(base / "Fonts");
        m_ResourcePathLocation.AddSearchPath(base / "Meshes");
        m_ResourcePathLocation.AddSearchPath(base / "UITextures");

#ifdef NUX_DEBUG
        fs::path debugBase = "../data";
        m_ResourcePathLocation.AddSearchPath(debugBase);
        m_ResourcePathLocation.AddSearchPath(debugBase / "Fonts");
        m_ResourcePathLocation.AddSearchPath(debugBase / "Meshes");
        m_ResourcePathLocation.AddSearchPath(debugBase / "UITextures");
#endif

        m_ResourcePathLocation.AddSearchPath(m_FontSearchPath);
        m_ResourcePathLocation.AddSearchPath(m_ShaderSearchPath);
        m_ResourcePathLocation.AddSearchPath(m_UITextureSearchPath);
    }

    std::string FindUITextureLocation(const char *ResourceFileName, bool ErrorOnFail)
    {
        nux::FilePath searchpath;
        searchpath.AddSearchPath(m_UITextureSearchPath);
        std::string path = searchpath.GetFile(ResourceFileName);

        if ((path == "") && ErrorOnFail) {
            nuxCriticalMsg("[FindResourceLocation] Failed to "
                           "locate ui texture file: %s.",
                           ResourceFileName);
            return std::string("");
        }

        return path;
    }

    std::string FindShaderLocation(const char *ResourceFileName, bool ErrorOnFail)
    {
        FilePath searchpath;
        searchpath.AddSearchPath(m_ShaderSearchPath);
        std::string path = searchpath.GetFile(ResourceFileName);

        if ((path == "") && ErrorOnFail) {
            nuxCriticalMsg("[FindResourceLocation] Failed to "
                           "locate shader file: %s.",
                           ResourceFileName);
            return std::string("");
        }

        return path;
    }

    std::string FindFontLocation(const char *ResourceFileName, bool ErrorOnFail)
    {
        FilePath searchpath;
        searchpath.AddSearchPath(m_FontSearchPath);
        std::string path = searchpath.GetFile(ResourceFileName);

        if ((path == "") && ErrorOnFail) {
            nuxCriticalMsg("[FindResourceLocation] Failed to "
                           "locate font file file: %s.",
                           ResourceFileName);
            return std::string("");
        }

        return path;
    }

    private:
    std::vector<std::string> m_FontSearchPath;
    std::vector<std::string> m_ShaderSearchPath;
    std::vector<std::string> m_UITextureSearchPath;
    FilePath m_ResourcePathLocation;
};
}

inline nux::NuxGraphicsResources &GNuxGraphicsResources = nux::NuxGraphicsResources::Instance();

#endif
