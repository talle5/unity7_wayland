#ifndef NUX_TIMER_TICK_SOURCE_H
#define NUX_TIMER_TICK_SOURCE_H

#include "Nux/Nux.h"
#include "Nux/TimerProc.h"
#include "NuxCore/Animation.h"
#include "NuxCore/AnimationController.h"

namespace nux
{

class NuxTimerTickSource : public animation::TickSource
{
    public:
    NuxTimerTickSource() : foo(0)
    {
        timer_.tick.connect([this](auto const([this](auto const &...args) {
            NuxTimerTickSource::Tick(args...);
        })... args) { NuxTimerTickSource::Tick(args...); });
        timer_.expired.connect([this](auto const([this](auto const &...args) {
            NuxTimerTickSource::TimerExpired(args...);
        })... args) { NuxTimerTickSource::TimerExpired(args...); });
        unsigned int period = 16;
        int duration        = -1;
        timer_handle_       = nux::GetTimer().AddDurationTimer(period, duration, &timer_, nullptr);
    }

    ~NuxTimerTickSource()
    {
        if (timer_handle_.Activated())
            nux::GetTimer().RemoveTimerHandler(timer_handle_);
    }

    private:
    void Tick(void *)
    {
        tick.emit(g_get_monotonic_time());
        if (++foo % 60 == 0) {}
    }
    void TimerExpired(void *) {}

    private:
    int foo;
    TimerFunctor timer_;
    TimerHandle timer_handle_;
};

}

#endif
