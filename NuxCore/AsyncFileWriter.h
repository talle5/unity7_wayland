

#ifndef NUXCORE_ASYNC_FILE_WRITER_H
#define NUXCORE_ASYNC_FILE_WRITER_H

#include "NuxCore/ModernSignals.h"
#include <string>

namespace nux
{

class AsyncFileWriter
{
    public:
    AsyncFileWriter(std::string const &filename);

    ~AsyncFileWriter();

    void Write(std::string const &data);

    void Close();

    [[nodiscard]] bool IsClosing() const;

    nux::SimpleSignal<void()> opened;
    nux::SimpleSignal<void()> closed;

    private:
    class Impl;
    Impl *pimpl;
};

}

#endif
