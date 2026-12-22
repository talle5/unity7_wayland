

#ifndef CANVAS_H
#define CANVAS_H

#include "Nux/View.h"

namespace nux
{
    class Canvas : public View
    {
    protected:
        void Draw(GraphicsEngine& graphics_engine, bool forceDraw);
        void DrawContent(GraphicsEngine& graphics_engine, bool forceDraw);
        virtual void Paint();
        void Invalidate();

        int GetLastWidth();
        int GetLastHeight();

    private:
        void PreLayoutManagement();
        long PostLayoutManagement(long layoutResult);
        void Recreate();
        
        int _last_width;
        int _last_height;
        bool _invalid;

    };
}

#endif
