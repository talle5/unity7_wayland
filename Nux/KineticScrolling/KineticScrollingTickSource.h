

#ifndef NUX_KS_TICK_SOURCE_H
#define NUX_KS_TICK_SOURCE_H

#include "../Nux/TimerProc.h"
#include <cstdint>
#include <sigc++/sigc++.h>

namespace nux::kinetic_scrolling
{

class TickSourceInterface
{
    public:
    virtual ~TickSourceInterface() {}
    virtual void Start() = 0;
    virtual void Stop()  = 0;

    sigc::signal<void, int> tick;
};

class TimerTickSource : public TickSourceInterface
{
    public:
    TimerTickSource()
    {
        timer_functor_.tick.connect(sigc::mem_fun(this, &TimerTickSource::Tick));
        timer_functor_.expired.connect(sigc::mem_fun(this, &TimerTickSource::TimerExpired));
    }

    virtual ~TimerTickSource() { Stop(); }

    virtual void Start()
    {
        timer_handle_
            = nux::GetTimer().AddDurationTimer(UPDATE_PERIOD, 100000000, &timer_functor_, nullptr);
        last_elapsed_time_ = 0;
    }

    virtual void Stop() { nux::GetTimer().RemoveTimerHandler(timer_handle_); }

    private:
    static constexpr int UPDATE_PERIOD = 16;

    void Tick(void *)
    {
        int delta_time     = timer_handle_.GetElapsedTimed() - last_elapsed_time_;
        last_elapsed_time_ = timer_handle_.GetElapsedTimed();
        tick.emit(delta_time);
    }

    void TimerExpired(void *) {}

    TimerHandle timer_handle_;
    TimerFunctor timer_functor_;
    int64_t last_elapsed_time_ = 0;
};

}

#endif
