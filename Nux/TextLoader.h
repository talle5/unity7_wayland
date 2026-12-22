


#ifndef NUX_LOADER_H
#define NUX_LOADER_H

#include <Nux/Nux.h>

namespace nux
{

class TextLoader
{
    public:
    enum TextAlignment {
        ALIGN_LEFT,
        ALIGN_CENTER,
        ALIGN_RIGHT,
    };

    TextLoader();
    ~TextLoader();

    Property<TextAlignment> alignment;

    Property<RGB> color;

    Property<std::string> font_name;

    Property<std::string> text;

    Property<int> font_size;

    Property<int> width;

    Property<int> minimum_width;

    Property<int> lines;

    std::shared_ptr<IOpenGLBaseTexture> CreateTexture();

    private:
    struct Impl;
    Impl *pimpl;
};

}

#endif