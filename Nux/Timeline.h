

#ifndef TIMELINE_H
#define TIMELINE_H

namespace nux
{
class Timeline
{
    public:
    Timeline(unsigned int msecs, const char *Caption);
    ~Timeline();

    void Stop();
    void Start();
    void Pause();
    void Rewind();

    double GetProgress();
    virtual double GetEasing();

    void DoTick(unsigned long msecs);

    bool Looping;
    unsigned long Duration;
    bool IsPlaying;

    nux::Signal<void(unsigned long)> NewFrame;
    nux::Signal<void()> Completed;
    nux::Signal<void()> Started;
    nux::Signal<void()> Paused;

    protected:
    unsigned long _ElapsedTime;
};





























































































}

#endif
