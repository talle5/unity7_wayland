

#ifndef NFILENAME_H
#define NFILENAME_H

#include <string>

namespace nux
{

class NFileName : public std::string
{
    public:
    NFileName() : std::string() {}
    NFileName(const NFileName &Filename) = default;

    NFileName(const std::string &str) : std::string(str) {}

    NFileName(const char *str) : std::string(str) {}

    void ConvertSlashToBackslash();

    void ConvertBackslashToSlash();

    void AddSlashAtEnd();

    void AddBackSlashAtEnd();

    void AddSlashAtStart();

    void AddBackSlashAtStart();

    void RemoveSlashAtEnd();

    void RemoveBackSlashAtEnd();

    void RemoveSlashAtStart();

    void RemoveBackSlashAtStart();

    void ConvertToCleanSlash();

    void ConvertToCleanBackslash();

    [[nodiscard]] std::string GetDrive() const;

    [[nodiscard]] std::string GetExtension() const;

    [[nodiscard]] std::string GetCleanFilename() const;

    [[nodiscard]] std::string GetFilenameNoExtension() const;

    [[nodiscard]] std::string GetBaseFilename() const;

    [[nodiscard]] std::string GetDirectoryPath() const;

    void ChangeFileExtension(const char *ext);
};

}

#endif
