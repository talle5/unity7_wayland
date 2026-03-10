#pragma once

#include "../NuxCore/Math/Point.h"

#include <gtk/gtk.h>

#include <epoxy/gl.h>
#include <list>

namespace nux
{

class Area;
class InputArea;
class InputAreaProximity;
class BaseWindow;

class GraphicsEngine
{
    private:
    Point2D<float> m_mouse_position;

    GraphicsEngine() {}
    ~GraphicsEngine() = default;

    public:
    GraphicsEngine(const GraphicsEngine &)            = delete;
    GraphicsEngine &operator=(const GraphicsEngine &) = delete;

    Point2D<float> GetMousePosition() const { return m_mouse_position; }

    // Método para o main.cpp (GTK) chamar
    void SetMousePosition(float x, float y)
    {
        m_mouse_position.x = x;
        m_mouse_position.y = y;
    }

    static GraphicsEngine &GetPtr()
    {
        static GraphicsEngine instance;
        return instance;
    }

    InputArea *keyboard_focus_ = nullptr;
    InputArea *mouse_focus_    = nullptr;
    std::list<InputArea *> keyboard_grab_stack_;
    std::list<InputAreaProximity *> area_proximities_;

    void ComputeLayoutNow(Area *area)
    {
        if (area) {}
    }

    void RenderCompositor(Area *root_view)
    {
        if (!root_view) {
            return;
        }

        BeginFrame();
        EndFrame();
    }

    void SetViewport(int x, int y, int w, int h) { glViewport(x, y, w, h); }
    void BeginFrame() {}
    void EndFrame() {}

    bool IsGLES2() const { return false; }
    bool SupportNPOT() const { return true; }
    bool SupportShaders() const { return true; }
};
}