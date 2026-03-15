

#ifndef NUX_CORE_ANIMATION_H
#define NUX_CORE_ANIMATION_H

#include "AnimationController.h"
#include "EasingCurve.h"
// class Sim

namespace nux::animation
{

class Animation
{
    public:
    enum State {
        Stopped,
        Paused,
        Running,
    };

    Animation() = default;

    ~Animation()
    {
        if (state_ != Stopped) {
            if (Controller *controller = Controller::Instance())
                controller->RemoveAnimation(this);
        }
    }

    void Pause()
    {
        if (state_ == Running) {
            state_ = Paused;
        }
    }

    void Resume()
    {
        if (state_ == Paused) {
            state_ = Running;
        }
    }

    void Start()
    {
        if (state_ == Stopped) {
            state_ = Running;
            Restart();
            Controller *controller = Controller::Instance();
            if (controller)
                controller->AddAnimation(this);
        }
    }

    void Stop()
    {
        if (state_ != Stopped) {
            state_ = Stopped;
            finished.emit();
            Controller *controller = Controller::Instance();
            if (controller)
                controller->RemoveAnimation(this);
        }
    }

    [[nodiscard]] State CurrentState() const { return state_; }
    nux::SimpleSignal<void()> finished;

    virtual void Advance(int msec) = 0;

    protected:
    virtual void Restart() = 0;

    private:
    State state_{Stopped};
};

template <typename T> class AnimateValue : public Animation
{
    public:
    AnimateValue();
    AnimateValue(int msec_duration);
    AnimateValue(T const &start, T const &finish, int msec_duration);

    AnimateValue &SetStartValue(T const &start);
    AnimateValue &SetFinishValue(T const &finish);
    AnimateValue &SetDuration(int msecs);
    AnimateValue &SetEasingCurve(EasingCurve const &curve);

    void Reverse();

    [[nodiscard]] virtual int Duration() const;
    [[nodiscard]] virtual int CurrentTimePosition() const;

    nux::SimpleSignal<void(T const &)> updated;

    T const &GetStartValue() const;
    T const &GetFinishValue() const;
    T const &GetCurrentValue() const;

    void Advance(int msec) override;

    protected:
    void Restart() override;

    private:
    int msec_current_;
    int msec_duration_;
    T start_value_;
    T finish_value_;
    T current_value_;
    EasingCurve easing_curve_;
};

template <typename T>
AnimateValue<T>::AnimateValue()
    : msec_current_(0), msec_duration_(0), start_value_(T()), finish_value_(T()),
      current_value_(start_value_)
{
}

template <typename T>
AnimateValue<T>::AnimateValue(int msec_duration)
    : msec_current_(0), msec_duration_(msec_duration), start_value_(T()), finish_value_(T()),
      current_value_(start_value_)
{
}

template <typename T>
AnimateValue<T>::AnimateValue(T const &start, T const &finish, int msec_duration)
    : msec_current_(0), msec_duration_(msec_duration), start_value_(start), finish_value_(finish),
      current_value_(start_value_)
{
}

template <typename T> AnimateValue<T> &AnimateValue<T>::SetStartValue(T const &start)
{
    start_value_ = start;
    return *this;
}

template <typename T> AnimateValue<T> &AnimateValue<T>::SetFinishValue(T const &finish)
{
    finish_value_ = finish;
    return *this;
}

template <typename T> AnimateValue<T> &AnimateValue<T>::SetDuration(int msecs)
{
    msec_duration_ = msecs;
    return *this;
}

template <typename T> AnimateValue<T> &AnimateValue<T>::SetEasingCurve(EasingCurve const &curve)
{
    easing_curve_ = curve;
    return *this;
}

template <typename T> int AnimateValue<T>::Duration() const { return msec_duration_; }

template <typename T> int AnimateValue<T>::CurrentTimePosition() const { return msec_current_; }

template <typename T> T const &AnimateValue<T>::GetStartValue() const { return start_value_; }

template <typename T> T const &AnimateValue<T>::GetFinishValue() const { return finish_value_; }

template <typename T> T const &AnimateValue<T>::GetCurrentValue() const { return current_value_; }

template <typename T> void AnimateValue<T>::Advance(int msec)
{
    if (CurrentState() != Running)
        return;

    msec_current_ += msec;
    if (msec_current_ >= msec_duration_) {
        msec_current_  = msec_duration_;
        current_value_ = finish_value_;
        updated.emit(current_value_);
        Stop();
    } else {
        double progress = msec_current_ / static_cast<double>(msec_duration_);
        double value    = easing_curve_.ValueForProgress(progress);

        T new_value = start_value_ + ((finish_value_ - start_value_) * value);

        if (new_value != current_value_) {
            current_value_ = new_value;
            updated.emit(current_value_);
        }
    }
}

template <typename T> void AnimateValue<T>::Restart()
{
    msec_current_  = 0;
    current_value_ = start_value_;
    updated.emit(current_value_);
}

template <typename T> void AnimateValue<T>::Reverse()
{
    std::swap(start_value_, finish_value_);

    if (CurrentState() != Stopped) {
        msec_current_ = msec_duration_ - msec_current_;
    }
}

}

#endif
