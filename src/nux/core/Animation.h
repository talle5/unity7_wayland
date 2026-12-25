

#ifndef NUX_CORE_ANIMATION_H
#define NUX_CORE_ANIMATION_H

#include "AnimationController.h"
#include "EasingCurve.h"
#include "ModernSignals.h"

namespace nux::animation {

class Animation {
public:
    Animation(Animation const&) = delete;
    Animation& operator=(Animation const&) = delete;
    enum State {
        Stopped,
        Paused,
        Running,
    };

    Animation() {}

    ~Animation() {
        if (state_ != Stopped) {
            if (Controller* controller = Controller::Instance())
                controller->RemoveAnimation(this);
        }
    }

    void Pause() {
        if (state_ == Running) {
            state_ = Paused;
        }
    }

    void Resume() {
        if (state_ == Paused) {
            state_ = Running;
        }
    }

    void Start() {
        if (state_ == Stopped) {
            state_ = Running;
            Restart();
            Controller* controller = Controller::Instance();
            if (controller)
                controller->AddAnimation(this);
        }
    }

    void Stop() {
        if (state_ != Stopped) {
            state_ = Stopped;
            finished.emit();
            Controller* controller = Controller::Instance();
            if (controller)
                controller->RemoveAnimation(this);
        }
    }

    [[nodiscard]] State CurrentState() const {
        return state_;
    }
    nux::Signal<void()> finished;

    virtual void Advance(int msec) = 0;

protected:
    virtual void Restart() = 0;

private:
    State state_{Stopped};
};

template <typename VALUE_TYPE>
class AnimateValue : public Animation {
public:
    AnimateValue();
    AnimateValue(int msec_duration);
    AnimateValue(VALUE_TYPE const& start, VALUE_TYPE const& finish, int msec_duration);

    AnimateValue& SetStartValue(VALUE_TYPE const& start);
    AnimateValue& SetFinishValue(VALUE_TYPE const& finish);
    AnimateValue& SetDuration(int msecs);
    AnimateValue& SetEasingCurve(EasingCurve const& curve);

    void Reverse();

    [[nodiscard]] virtual int Duration() const;
    [[nodiscard]] virtual int CurrentTimePosition() const;

    nux::Signal<void(VALUE_TYPE const&)> updated;

    VALUE_TYPE const& GetStartValue() const;
    VALUE_TYPE const& GetFinishValue() const;
    VALUE_TYPE const& GetCurrentValue() const;

    void Advance(int msec) override;

protected:
    void Restart() override;

private:
    int msec_current_;
    int msec_duration_;
    VALUE_TYPE start_value_;
    VALUE_TYPE finish_value_;
    VALUE_TYPE current_value_;
    EasingCurve easing_curve_;
};

template <typename VALUE_TYPE>
AnimateValue<VALUE_TYPE>::AnimateValue()
    : msec_current_(0),
      msec_duration_(0),
      start_value_(VALUE_TYPE()),
      finish_value_(VALUE_TYPE()),
      current_value_(start_value_) {}

template <typename VALUE_TYPE>
AnimateValue<VALUE_TYPE>::AnimateValue(int msec_duration)
    : msec_current_(0),
      msec_duration_(msec_duration),
      start_value_(VALUE_TYPE()),
      finish_value_(VALUE_TYPE()),
      current_value_(start_value_) {}

template <typename VALUE_TYPE>
AnimateValue<VALUE_TYPE>::AnimateValue(VALUE_TYPE const& start, VALUE_TYPE const& finish,
                                       int msec_duration)
    : msec_current_(0),
      msec_duration_(msec_duration),
      start_value_(start),
      finish_value_(finish),
      current_value_(start_value_) {}

template <typename VALUE_TYPE>
AnimateValue<VALUE_TYPE>& AnimateValue<VALUE_TYPE>::SetStartValue(VALUE_TYPE const& start) {
    start_value_ = start;
    return *this;
}

template <typename VALUE_TYPE>
AnimateValue<VALUE_TYPE>& AnimateValue<VALUE_TYPE>::SetFinishValue(VALUE_TYPE const& finish) {
    finish_value_ = finish;
    return *this;
}

template <typename VALUE_TYPE>
AnimateValue<VALUE_TYPE>& AnimateValue<VALUE_TYPE>::SetDuration(int msecs) {
    msec_duration_ = msecs;
    return *this;
}

template <typename VALUE_TYPE>
AnimateValue<VALUE_TYPE>& AnimateValue<VALUE_TYPE>::SetEasingCurve(EasingCurve const& curve) {
    easing_curve_ = curve;
    return *this;
}

template <typename VALUE_TYPE>
int AnimateValue<VALUE_TYPE>::Duration() const {
    return msec_duration_;
}

template <typename VALUE_TYPE>
int AnimateValue<VALUE_TYPE>::CurrentTimePosition() const {
    return msec_current_;
}

template <typename VALUE_TYPE>
VALUE_TYPE const& AnimateValue<VALUE_TYPE>::GetStartValue() const {
    return start_value_;
}

template <typename VALUE_TYPE>
VALUE_TYPE const& AnimateValue<VALUE_TYPE>::GetFinishValue() const {
    return finish_value_;
}

template <typename VALUE_TYPE>
VALUE_TYPE const& AnimateValue<VALUE_TYPE>::GetCurrentValue() const {
    return current_value_;
}

template <typename VALUE_TYPE>
void AnimateValue<VALUE_TYPE>::Advance(int msec) {
    if (CurrentState() != Running)
        return;

    msec_current_ += msec;
    if (msec_current_ >= msec_duration_) {
        msec_current_ = msec_duration_;
        current_value_ = finish_value_;
        updated.emit(current_value_);
        Stop();
    } else {
        double progress = msec_current_ / static_cast<double>(msec_duration_);
        double value = easing_curve_.ValueForProgress(progress);

        VALUE_TYPE new_value = start_value_ + ((finish_value_ - start_value_) * value);

        if (new_value != current_value_) {
            current_value_ = new_value;
            updated.emit(current_value_);
        }
    }
}

template <typename VALUE_TYPE>
void AnimateValue<VALUE_TYPE>::Restart() {
    msec_current_ = 0;
    current_value_ = start_value_;
    updated.emit(current_value_);
}

template <typename VALUE_TYPE>
void AnimateValue<VALUE_TYPE>::Reverse() {
    std::swap(start_value_, finish_value_);

    if (CurrentState() != Stopped) {
        msec_current_ = msec_duration_ - msec_current_;
    }
}

}  // namespace nux::animation

#endif
