

#ifndef NUX_CORE_ANIMATION_CONTROLLER_H
#define NUX_CORE_ANIMATION_CONTROLLER_H

#include "ModernSignals.h"

namespace nux::animation
{
class Animation;

class TickSource
{
    public:
    virtual ~TickSource();

    nux::Signal<void(long long)> tick;
};

class Controller
{
    public:
    static Controller *Instance();

    Controller();
    virtual ~Controller();

    virtual void AddAnimation(Animation *animation)    = 0;
    virtual void RemoveAnimation(Animation *animation) = 0;

    [[nodiscard]] virtual bool HasRunningAnimations() const = 0;

    private:
    Controller(Controller const &)            = delete;
    Controller &operator=(Controller const &) = delete;
};

class AnimationController : public Controller, public nux::Trackable
{
    public:
    AnimationController(TickSource &tick_source);
    ~AnimationController() override;

    virtual void OnTick(long long tick);

    void AddAnimation(Animation *animation) override;
    void RemoveAnimation(Animation *animation) override;

    [[nodiscard]] bool HasRunningAnimations() const override;

    private:
    struct Impl;
    Impl *pimpl;
};

}

#endif
