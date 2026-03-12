

#ifndef NUXCORE_ASYNC_FILE_WRITER_H
#define NUXCORE_ASYNC_FILE_WRITER_H

#include <string>
#include <sigc++/sigc++.h>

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

  sigc::signal<void()> opened;
  sigc::signal<void()> closed;

private:
  class Impl;
  Impl* pimpl;
};

}

#endif
