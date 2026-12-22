

#ifndef TIMERPROC_H
#define TIMERPROC_H

#include <deque>
#include <list>
#include <memory>

#include "NuxCore/ModernSignals.h"

namespace nux
{

class TimerHandler;


class TimeOutSignal : public nux::Trackable
{
    public:
    nux::Signal<void(void *)> tick;
    nux::Signal<void(void *)> expired;
};
using TimerFunctor = TimeOutSignal;

class TimerObject;

class TimerHandle
{
    public:
    TimerHandle();
    TimerHandle(TimerObject *timer_object);
    TimerHandle(const TimerHandle &);

    TimerHandle &operator=(const TimerHandle &);
    std::shared_ptr<TimerObject> const &operator->() const;
    bool operator==(TimerHandle const &h) const;

    [[nodiscard]] bool Activated() const;



    [[nodiscard]] float GetProgress() const;
    [[nodiscard]] float GetProgressDelta() const;

    [[nodiscard]] int GetScheduledIterationCount() const;
    [[nodiscard]] int GetProgressIterationCount() const;
    [[nodiscard]] int GetElapsedTimed() const;

    private:
    std::shared_ptr<TimerObject> m_d;
};


class TimerHandler
{
    public:
    enum {
        TIMERTYPE_UNKNONW = 0L,
        TIMERTYPE_PERIODIC,
        TIMERTYPE_DURATION,
        TIMERTYPE_ITERATION,
    };

    using TimerState = enum {
        TIMER_STATE_STOPED,
        TIMER_STATE_PAUSED,
        TIMER_STATE_RUNNING,
    };

    TimerHandler(WindowThread *window_thread);



    TimerHandle AddOneShotTimer(unsigned int period, TimeOutSignal *timeout_signal, void *Data,
                                WindowThread *window_thread = nullptr);


    TimerHandle AddDurationTimer(unsigned int period, int Duration, TimeOutSignal *timeout_signal,
                                 void *Data);


    TimerHandle AddIterativeTimer(unsigned int period, int NumberOfIteration,
                                  TimeOutSignal *timeout_signal, void *Data);



    bool FindTimerHandle(TimerHandle &handle);



    bool RemoveTimerHandler(TimerHandle &handle);



    bool PauseTimer(TimerHandle &handle);



    bool ResumeTimer(TimerHandle &handle);



    int DelayUntilNextTimerExpires();

    int ExecTimerHandler(unsigned int timer_id);


    void StartEarlyTimerObjects();

    private:

    TimerHandler(const TimerHandler &);


    TimerHandler &operator=(const TimerHandler &);

    WindowThread *window_thread_;

    bool is_processing_timers_{false};
    void AddHandle(TimerHandle const &);
    unsigned int GetNumPendingHandler();

    std::deque<TimerHandle> timer_handler_queue_;
    std::list<TimerHandle> early_timer_handlers_;

};

}

#endif
