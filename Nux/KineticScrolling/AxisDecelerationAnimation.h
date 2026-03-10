

#ifndef NUX_AXIS_DECELERATION_ANIMATION_H
#define NUX_AXIS_DECELERATION_ANIMATION_H

#include <cmath>

namespace nux
{


class AxisDecelerationAnimation
{
    public:
    void SetOvershootBoundsEnabled(bool enable) { overshoot_bounds_ = enable; }

    void SetMinimumPosition(float min_pos) { min_pos_ = min_pos; }
    void SetMaximumPosition(float max_pos) { max_pos_ = max_pos; }
    void SetStartPosition(float position) { start_pos_ = position; }

    void SetStartVelocity(float velocity) { start_vel_ = velocity; }

    void Start()
    {
        elapsed_time_ = 0;
        pos_          = start_pos_;
        vel_          = start_vel_;
    }

    void Update(int delta_time)
    {
        if (!IsActive())
            return;

        elapsed_time_ += delta_time;

        if (vel_ != 0.0f) {
            float prev_vel  = vel_;
            vel_           *= pow(decay_constant_, (float)delta_time / 16.0f);

            if (std::abs(vel_) < MINIMUM_VELOCITY)
                vel_ = 0.0f;

            pos_ += (prev_vel + vel_) * delta_time / 2.0f;
        }

        if (overshoot_bounds_)
            PullBackIfBeyondBoundaries(delta_time);
        else
            StopIfBeyondBoundaries();
    }

    float GetPosition() const { return pos_; }

    bool IsActive() const
    {
        if (overshoot_bounds_) {
            return std::abs(vel_) > 0.0f || pos_ < min_pos_ || pos_ > max_pos_;
        }
        return std::abs(vel_) > 0.0f;
    }

    private:
    void PullBackIfBeyondBoundaries(int delta_time)
    {
        float target = 0.0f;
        if (pos_ < min_pos_)
            target = min_pos_;
        else if (pos_ > max_pos_)
            target = max_pos_;
        else
            return;

        float diff  = target - pos_;
        pos_       += diff * (1.0f - pow(overshoot_constant_, (float)delta_time / 16.0f));


        if (std::abs(diff) < 0.1f && std::abs(vel_) < MINIMUM_VELOCITY) {
            pos_ = target;
            vel_ = 0.0f;
        }
    }

    void StopIfBeyondBoundaries()
    {
        if (pos_ < min_pos_) {
            pos_ = min_pos_;
            vel_ = 0.0f;
        } else if (pos_ > max_pos_) {
            pos_ = max_pos_;
            vel_ = 0.0f;
        }
    }

    static inline const float MINIMUM_VELOCITY = 0.07f;
    float start_pos_                           = 0.0f;
    float start_vel_                           = 0.0f;
    float pos_                                 = 0.0f;
    float vel_                                 = 0.0f;
    float min_pos_                             = 0.0f;
    float max_pos_                             = 0.0f;
    int elapsed_time_                          = 0;
    float decay_constant_                      = 0.95f;
    float overshoot_constant_                  = 0.85f;
    bool overshoot_bounds_                     = true;
};

}
#endif
