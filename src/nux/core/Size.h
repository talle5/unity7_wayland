

#ifndef NUX_CORE_SIZE_H
#define NUX_CORE_SIZE_H

namespace nux {

class Size {
public:
    int width;
    int height;

    Size() : width(0), height(0) {}

    Size(int w, int h) : width(w), height(h) {}

    bool operator==(const Size& rhs) {
        return (this->width == rhs.width) && (this->height == rhs.height);
    }

    bool operator!=(const Size& rhs) {
        return !(*this == rhs);
    }
};

}  // namespace nux

#endif
