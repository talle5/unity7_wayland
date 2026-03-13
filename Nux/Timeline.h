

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

    nux::SimpleSignal<void(unsigned long)> NewFrame;
    nux::SimpleSignal<void()> Completed;
    nux::SimpleSignal<void()> Started;
    nux::SimpleSignal<void()> Paused;

    protected:
    unsigned long _ElapsedTime;
};

}

#endif
