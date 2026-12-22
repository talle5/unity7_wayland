

#ifndef NUXCORE_ASYNC_FILE_WRITER_H
#define NUXCORE_ASYNC_FILE_WRITER_H

#include <string>
#include "ModernSignals.h"

namespace nux
{


class AsyncFileWriter
{
public:
  AsyncFileWriter(std::string const& filename);


  ~AsyncFileWriter();


  void Write(std::string const& data);


  void Close();

  [[nodiscard]] bool IsClosing() const;

  nux::Signal<void()> opened;
  nux::Signal<void()> closed;

private:
  class Impl;
  Impl* pimpl;
};

}

#endif
