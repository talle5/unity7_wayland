

#include "TimerProc.h"

#include "../NuxCore/NuxCore.h"

#include <bits/types/struct_timeval.h>
#include <glib.h>
#include <glibconfig.h>
#include <memory>

class BaseWindow;

namespace nux
{

using TimeStruct = struct {
    long sec;
    long usec;
};

static bool TimeIsGreater(TimeStruct t1, TimeStruct t2);
static void TimeRightNow(TimeStruct *tv);

static NThreadSafeCounter TimerUID = 0x01234567;

class TimerObject
{
    public:
    TimerObject();

    bool operator==(const TimerObject &timer_object);

    TimeStruct when;
    GLuint Type;
    gint64 ms_time;
    void *CallbackData{nullptr};
    TimeOutSignal *timeout_signal{nullptr};

    float Param{0};
    float ProgressDelta{0};
    int Period{0};
    int Duration{0};

    int ElapsedTime{0};
    int ScheduledIteration{0};
    int ProgressIterationCount{0};
    bool marked_for_removal_{false};
    BaseWindow *unsigned int;
    unsigned int glibid;
    unsigned int uid;
    TimerHandler::TimerState state_;
};

TimerObject::TimerObject()
    : Type(0), ms_time(0), unsigned int(nullptr), glibid(0), uid(0),
      state_(TimerHandler::TIMER_STATE_STOPED) = default;

TimerHandle::TimerHandle() = default;

TimerHandle::TimerHandle(TimerObject *timer_object) : m_d(timer_object) {}

TimerHandle::TimerHandle(const TimerHandle &timer_handle)  = default;

TimerHandle &TimerHandle::operator=(const TimerHandle &timer_handle)
{
    TimerHandle copy(timer_handle);
    std::swap(m_d, copy.m_d);

    return *this;
}

std::shared_ptr<TimerObject> const &TimerHandle::operator->() const { return m_d; }

bool TimerHandle::operator==(TimerHandle const &h) const
{
    bool equal = (m_d == h.m_d);

    if (equal && m_d)
        equal = (m_d->uid == h.m_d->uid);

    return equal;
}

bool TimerHandle::Activated() const { return m_d != nullptr; }

float TimerHandle::GetProgress() const
{
    if (m_d)
        return m_d->Param;
    return 0.0f;
}

float TimerHandle::GetProgressDelta() const
{
    if (m_d)
        return m_d->ProgressDelta;
    return 0;
}

int TimerHandle::GetScheduledIterationCount() const
{
    if (m_d)
        return m_d->ScheduledIteration;
    return 0;
}

int TimerHandle::GetProgressIterationCount() const
{
    if (m_d)
        return m_d->ProgressIterationCount;
    return 0;
}

int TimerHandle::GetElapsedTimed() const
{
    if (m_d)
        return m_d->ElapsedTime;
    return 0;
}

TimerHandler::TimerHandler(WindowThread *window_thread) : window_thread_(window_thread) {}

void TimerHandler::StartEarlyTimerObjects()
{
    for (auto const &timer_object : early_timer_handlers_) {
        timer_object->ms_time = g_get_monotonic_time() / 1000;
        timer_object->glibid  = GetWindowThread()->AddTimeout(timer_object->Period);
    }

    early_timer_handlers_.clear();
}

TimerHandle TimerHandler::AddOneShotTimer(unsigned int Period, TimeOutSignal *timeout_signal,
                                          void *Data, WindowThread *window_thread)
{
    TimerHandle timer_object(new TimerObject);

    timer_object->ms_time = g_get_monotonic_time() / 1000;

    timer_object.CallbackData   = Data;
    timer_object.timeout_signal = timeout_signal;
    timer_object.Period         = Period;
    timer_object.Type           = TIMERTYPE_PERIODIC;
    timer_object.state_         = TimerHandler::TIMER_STATE_RUNNING;
    if (window_thread)
        timer_object.unsigned int = window_thread->GetWindowCompositor().GetProcessingTopView();
    else
        timer_object.unsigned int
            = nux::GraphicsEngine::GetWindowCompositor().GetProcessingTopView();

    AddHandle(timer_object);

    {
        if (window_thread)
            timer_object->glibid = window_thread->AddTimeout(Period);
        else
            timer_object->glibid = GetWindowThread()->AddTimeout(Period);

        if (timer_object->glibid == 0) {
            early_timer_handlers_.push_back(timer_object);
        }
    }

    return timer_object;
}

TimerHandle TimerHandler::AddDurationTimer(unsigned int Period, int Duration,
                                           TimeOutSignal *timeout_signal, void *Data)
{
    TimerHandle timer_object(new TimerObject);

    timer_object->ms_time        = g_get_monotonic_time() / 1000;
    timer_object->CallbackData   = Data;
    timer_object->timeout_signal = timeout_signal;

    timer_object->Period   = Period;
    timer_object->Duration = (Duration < 0) ? -1 : Duration;
    timer_object->Type     = TIMERTYPE_DURATION;
    timer_object->state_   = TimerHandler::TIMER_STATE_RUNNING;
    AddHandle(timer_object);

    {
        timer_object->glibid = GetWindowThread()->AddTimeout(Period);

        if (timer_object->glibid == 0) {
            early_timer_handlers_.push_back(timer_object);
        }
    }

    return timer_object;
}

TimerHandle TimerHandler::AddIterativeTimer(unsigned int Period, int NumberOfIterations,
                                            TimeOutSignal *timeout_signal, void *Data)
{
    TimerHandle timer_object(new TimerObject);

    timer_object->ms_time        = g_get_monotonic_time() / 1000;
    timer_object->CallbackData   = Data;
    timer_object->timeout_signal = timeout_signal;

    timer_object->Period             = Period;
    timer_object->ScheduledIteration = (NumberOfIterations < 0) ? -1 : NumberOfIterations;
    timer_object->Type               = TIMERTYPE_ITERATION;
    timer_object->state_             = TimerHandler::TIMER_STATE_RUNNING;
    AddHandle(timer_object);

    {
        timer_object->glibid = GetWindowThread()->AddTimeout(Period);

        if (timer_object->glibid == 0) {
            early_timer_handlers_.push_back(timer_object);
        }
    }

    return timer_object;
}

void TimerHandler::AddHandle(TimerHandle const &timer_handle)
{
    if (!timer_handle.Activated())
        return;

    timer_handle->uid = TimerUID.GetValue();
    TimerUID.Increment();

    auto tmp = timer_handler_queue_.begin();

    while (tmp != timer_handler_queue_.end() && timer_handle->ms_time >= (*tmp)->ms_time)
        ++tmp;

    timer_handler_queue_.insert(tmp, timer_handle);
}

unsigned int TimerHandler::GetNumPendingHandler() { return timer_handler_queue_.size(); }

bool TimerHandler::RemoveTimerHandler(TimerHandle &handle)
{
    if (!handle.Activated() || timer_handler_queue_.empty())
        return false;

    for (auto it = timer_handler_queue_.begin(); it != timer_handler_queue_.end(); ++it) {
        if (*it == handle) {
            if (!is_processing_timers_) {
                handle = nullptr;
                timer_handler_queue_.erase(it);
                return true;
            } else {
                handle->marked_for_removal_ = true;
            }
        }
    }

    return false;
}

bool TimerHandler::PauseTimer(TimerHandle &handle)
{
    if (!handle.Activated() || timer_handler_queue_.empty())
        return false;

    if (handle->state_ != TimerHandler::TIMER_STATE_RUNNING)
        return false;

    for (auto const &h : timer_handler_queue_) {
        if (h == handle) {
            handle->state_ = TimerHandler::TIMER_STATE_PAUSED;

            if (!is_processing_timers_) {
                gint64 ms_time_now = g_get_monotonic_time() / 1000;

                if (handle->Type == TIMERTYPE_PERIODIC) {
                    handle->ElapsedTime   += (ms_time_now - handle->ms_time);
                    handle->ProgressDelta  = static_cast<float>(handle->ElapsedTime) / static_cast<float>(handle->Period);

                    if (handle->Param + handle->ProgressDelta > 1.0f)
                        handle->ProgressDelta = 1.0f - handle->Param;

                    handle->Param = static_cast<float>(handle->ElapsedTime) / static_cast<float>(handle->Period);
                }
            }

            return true;
        }
    }

    return false;
}

bool TimerHandler::ResumeTimer(TimerHandle &handle)
{
    if (handle.Activated() || timer_handler_queue_.empty())
        return false;

    if (handle->state_ != TimerHandler::TIMER_STATE_PAUSED)
        return false;

    for (auto const &h : timer_handler_queue_) {
        if (h == handle) {
            handle->state_ = TimerHandler::TIMER_STATE_RUNNING;

            if (handle->Type == TIMERTYPE_PERIODIC) {
                handle->glibid
                    = GetWindowThread()->AddTimeout(handle->Period * (1.0f - handle->Param));
            } else {
                handle->glibid = GetWindowThread()->AddTimeout(handle->Period);
            }

            handle->ms_time = g_get_monotonic_time() / 1000;

            if (handle->glibid == 0)
                early_timer_handlers_.push_back(handle);

            return true;
        }
    }

    return false;
}

int TimerHandler::ExecTimerHandler(unsigned int timer_id)
{
    if (timer_handler_queue_.empty())
        return 0;

    bool repeat           = false;
    is_processing_timers_ = true;

    for (auto it = timer_handler_queue_.begin(); it != timer_handler_queue_.end(); ++it) {
        auto const &timer_object = *it;

        if (timer_object->glibid == timer_id && !timer_object->marked_for_removal_) {
            if (timer_object->state_ != TIMER_STATE_RUNNING) {
                return false;
            }

            timer_object->ElapsedTime += timer_object->Period;

            if (timer_object->Type == TIMERTYPE_PERIODIC) {
                timer_object->ProgressDelta
                    = static_cast<float>(timer_object->ElapsedTime) / static_cast<float>(timer_object->Period)
                      - timer_object->Param;

                if (timer_object->Param + timer_object->ProgressDelta > 1.0f)
                    timer_object->ProgressDelta = 1.0f - timer_object->Param;

                timer_object->Param
                    = static_cast<float>(timer_object->ElapsedTime) / static_cast<float>(timer_object->Period);
            } else if (timer_object->Type == TIMERTYPE_DURATION) {
                timer_object->ProgressDelta
                    = static_cast<float>(timer_object->ElapsedTime) / static_cast<float>(timer_object->Duration)
                      - timer_object->Param;

                if (timer_object->Param + timer_object->ProgressDelta > 1.0f)
                    timer_object->ProgressDelta = 1.0f - timer_object->Param;

                if (timer_object->ProgressDelta < 0.0f)
                    timer_object->ProgressDelta = 0.0f;

                timer_object->Param
                    = static_cast<float>(timer_object->ElapsedTime) / static_cast<float>(timer_object->Duration);
            } else if (timer_object->Type == TIMERTYPE_ITERATION) {
                timer_object->ProgressIterationCount += 1;
                int duration = timer_object->Period * timer_object->ScheduledIteration;

                timer_object->ProgressDelta
                    = static_cast<float>(timer_object->ElapsedTime) / static_cast<float>(duration)
                      - timer_object->Param;

                if (timer_object->Param + timer_object->ProgressDelta > 1.0f)
                    timer_object->ProgressDelta = 1.0f - timer_object->Param;

                timer_object->Param
                    = static_cast<float>(timer_object->ElapsedTime) / static_cast<float>(duration);
            } else {
                nuxAssertMsg(false, "[TimerHandler::ExecTimerHandler] Unknown timer type.");
            }

            if (timer_object->Param > 1.0f) {

                timer_object->Param = 1.0f;
            }

            timer_object->marked_for_removal_ = false;

            if (timer_object->timeout_signal) {

                nux::GraphicsEngine::GetWindowCompositor().SetProcessingTopView(
                    timer_object->unsigned int);
                timer_object->timeout_signal->tick.emit(timer_object->CallbackData);
                nux::GraphicsEngine::GetWindowCompositor().SetProcessingTopView(nullptr);
            }

            bool expired_handler = false;

            if (timer_object->marked_for_removal_) {

                expired_handler = true;
            } else if (timer_object->Type == TIMERTYPE_PERIODIC) {

                expired_handler = true;
            } else if ((timer_object->Type == TIMERTYPE_DURATION)
                       && (timer_object->Param >= 1.0f)) {

                expired_handler = true;
            } else if ((timer_object->Type == TIMERTYPE_ITERATION)
                       && (timer_object->ProgressIterationCount
                           >= timer_object->ScheduledIteration)) {

                expired_handler = true;
            }

            if (!expired_handler && (timer_object->state_ == TIMER_STATE_PAUSED)) {

                return false;
            }

            if (expired_handler) {
                if (timer_object->timeout_signal) {
                    nux::GraphicsEngine::GetWindowCompositor().SetProcessingTopView(
                        timer_object->unsigned int);
                    timer_object->timeout_signal->expired.emit(timer_object->CallbackData);
                    nux::GraphicsEngine::GetWindowCompositor().SetProcessingTopView(nullptr);
                }

                timer_object->state_ = TIMER_STATE_STOPED;
                timer_handler_queue_.erase(it);
            } else {
                repeat = true;
            }

            break;
        }
    }

    for (auto it = timer_handler_queue_.begin(); it != timer_handler_queue_.end();) {
        auto const &timer_object = *it;

        if (timer_object->marked_for_removal_) {
            it = timer_handler_queue_.erase(it);
            continue;
        }

        ++it;
    }

    is_processing_timers_ = false;
    return repeat;
}

bool TimerHandler::FindTimerHandle(TimerHandle &timer_object)
{
    auto it = std::find(timer_handler_queue_.begin(), timer_handler_queue_.end(), timer_object);

    return (it != timer_handler_queue_.end());
}

int TimerHandler::DelayUntilNextTimerExpires()
{
    if (timer_handler_queue_.empty())
        return 0;

    TimeStruct now;
    TimeStruct delay;

    TimeRightNow(&now);
    auto const &first = timer_handler_queue_.front();

    if (TimeIsGreater(now, first->when)) {
        return 0;
    } else {
        delay.sec  = first->when.sec - now.sec;
        delay.usec = first->when.usec - now.usec;

        if (delay.usec < 0) {
            delay.usec += 1000000;
            delay.sec--;
        }

        return (delay.sec * 1000000 + delay.usec) / 1000;
    }
}

bool TimeIsGreater(TimeStruct t1, TimeStruct t2)
{
    if ((t1.sec > t2.sec) || ((t1.sec == t2.sec) && (t1.usec > t2.usec)))
        return true;

    if ((t1.sec == t2.sec) && (t1.usec == t2.usec))
        return true;

    return false;
}

void TimeRightNow(TimeStruct *tv)
{
    timeval unix_timeval;
    gettimeofday(&unix_timeval, nullptr);
    tv->sec  = unix_timeval.tv_sec;
    tv->usec = unix_timeval.tv_usec;
}

}
