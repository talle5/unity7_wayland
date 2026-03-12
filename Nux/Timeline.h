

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

    sigc::signal<void(unsigned long)> NewFrame;
    sigc::signal<void()> Completed;
    sigc::signal<void()> Started;
    sigc::signal<void()> Paused;

    protected:
    unsigned long _ElapsedTime;
};





























































































}

#endif
