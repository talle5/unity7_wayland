



#include "Timeline.h"

namespace nux
{

Timeline::Timeline(unsigned int msecs, const char * )
    : Object(true)
{
    Looping   = false;
    IsPlaying = false;
    Duration  = msecs;
    Rewind();
    SinkReference();
    nux::GetWindowThread()->AddTimeline(this);
}

Timeline::~Timeline() = default;

void Timeline::Stop()
{
    Pause();
    Rewind();
}

void Timeline::Start()
{
    IsPlaying = true;
    Started.emit();
}

void Timeline::Pause()
{
    IsPlaying = false;
    Paused.emit();
}

void Timeline::Rewind() { _ElapsedTime = 0; }

double Timeline::GetProgress() { return static_cast<float>(_ElapsedTime) / Duration; }

double Timeline::GetEasing()
{

    return GetProgress();
}

void Timeline::DoTick(unsigned long msecs)
{
    if (msecs < 1)
        return;

    _ElapsedTime += msecs;
    if (Looping)
        _ElapsedTime %= Duration;

    unsigned long remainder = 0;
    if (_ElapsedTime > Duration) {
        remainder    = _ElapsedTime - Duration;
        _ElapsedTime = Duration;
    }

    NewFrame.emit(msecs);

    if (remainder > 0) {
        nux::GetWindowThread()->RemoveTimeline(this);
        IsPlaying = false;
        Completed.emit();

    }
}
}
