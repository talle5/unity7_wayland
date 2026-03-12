

#ifndef CLIENTAREA_H
#define CLIENTAREA_H

#include "IOpenGLTexture2D.h"
#include "Utils.h"
#include "View.h"

namespace nux
{

class ClientArea;

struct ClientAreaDraw {
    ClientArea *clientarea;
    Geometry clipgeometry;
};

class ClientArea : public View
{
    public:
    ClientArea();
    ~ClientArea() override;

    virtual void BeginDraw(GraphicsEngine &graphics_engine, bool force_draw);
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    void EnableClientDraw(bool b) { m_IsClientAreaEnabled = b; };
    [[nodiscard]] bool IsClientDrawEnabled() const { return m_IsClientAreaEnabled; };

    virtual void ClientDraw(GraphicsEngine &graphics_engine, DrawAreaContext &ctx,
                            bool force_draw);
    virtual void RecvMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    virtual void RecvMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    virtual void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                               unsigned long key_flags);
    virtual void RecvMouseMove(int x, int y, int dx, int dy, unsigned long button_flags,
                               unsigned long key_flags);
    virtual void RecvKeyEvent(unsigned long,
                              unsigned long,
                              unsigned long,
                              const char *,
                              unsigned short
    );

    sigc::signal<void(DrawAreaContext(bool))> sigClientDraw;
    void SetClientViewport(GraphicsEngine &graphics_engine);
    void Setup2DMode(GraphicsEngine &graphics_engine);






    std::shared_ptr<IOpenGLFrameBufferObject> m_FrameBufferObject;

    protected:
    bool AcceptKeyNavFocus() override;

    private:
    std::shared_ptr<nux::IOpenGLTexture2D> m_MainColorRT;
    std::shared_ptr<nux::IOpenGLTexture2D> m_MainDepthRT;

    DrawAreaContext m_ctx;
    bool m_IsClientAreaEnabled;
};

}

#endif
