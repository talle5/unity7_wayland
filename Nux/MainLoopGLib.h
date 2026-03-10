#ifndef _NUX_MAIN_LOOP_GLIB_H
#define _NUX_MAIN_LOOP_GLIB_H

#include <functional>
#include <glib.h>

namespace nux {
    class MainLoop {
    public:
        static MainLoop& GetPtr() {
            static MainLoop instance;
            return instance;
        }


        void AddTimeout(int msec, std::function<void()> callback) {
            g_timeout_add(msec, [](gpointer data) -> gboolean {
                auto* cb = static_cast<std::function<void()>*>(data);
                (*cb)();
                return G_SOURCE_CONTINUE; 
            }, new std::function<void()>(callback));
        }


        void Run() {} 
        void Stop() { g_application_quit(g_ptr_app); }
    };
}
#endif
