

#ifndef NUX_KINETIC_AXIS_SCROLLER_H
#define NUX_KINETIC_AXIS_SCROLLER_H

#include "AxisDecelerationAnimation.h"
#include "KineticScrollingEnums.h"
#include "VelocityCalculator.h"
#include <cmath>
#include <cstdlib>

namespace nux
{

class KineticAxisScroller
{
    public:
    static inline const float MINIMUM_FLICK_SPEED = 0.003f;
    static inline const float FLICK_BOOST         = 2.0f;
    static constexpr int MOVEMENT_THRESHOLD       = 5;

    KineticAxisScroller()
    {
        viewport_length_      = 0.0f;
        content_length_       = 0.0f;
        content_pos_          = 0.0f;
        min_content_pos_      = 0.0f;
        bounds_behavior_      = DragAndOvershootBounds;
        state_                = KineticScrollerAxisStateIdle;
        accumulated_movement_ = 0;
    }

    virtual ~KineticAxisScroller() = default;

    void SetViewportLength(int length)
    {
        viewport_length_ = (float)length;
        CalculateContentPosLimits();
    }

    int GetViewportLength() const { return (int)viewport_length_; }

    void SetContentLength(int length)
    {
        content_length_ = (float)length;
        CalculateContentPosLimits();
    }

    int GetContentLength() const { return (int)content_length_; }

    void SetContentPosition(int pos) { content_pos_ = (float)pos; }

    void SetBoundsBehavior(BoundsBehavior bounds_behavior)
    {
        bounds_behavior_ = bounds_behavior;
        deceleration_animation_.SetOvershootBoundsEnabled(bounds_behavior
                                                          != BoundsBehavior::StopAtBounds);
    }

    void ProcessFingerDown()
    {
        switch (state_) {
        case KineticScrollerAxisStateIdle:
        case KineticScrollerAxisStateMovingByInertia:
            state_                = KineticScrollerAxisStatePressed;
            accumulated_movement_ = 0;
            break;
        default:
            break;
        }
    }

    void ProcessFingerUp()
    {
        velocity_calculator_.ProcessMovement(0);
        float velocity = velocity_calculator_.CalculateVelocity();

        if (std::abs(velocity) < MINIMUM_FLICK_SPEED)
            velocity = 0.0f;
        else
            velocity *= FLICK_BOOST;

        deceleration_animation_.SetMinimumPosition(min_content_pos_);
        deceleration_animation_.SetMaximumPosition(0.0f);
        deceleration_animation_.SetStartPosition(content_pos_);
        deceleration_animation_.SetStartVelocity(velocity);
        deceleration_animation_.Start();

        state_ = KineticScrollerAxisStateMovingByInertia;
    }

    void ProcessFingerDrag(int movement)
    {
        movement = LimitOutOfBoundsMovement(movement, (int)content_pos_, (int)min_content_pos_);

        if (movement == 0)
            return;

        if (state_ == KineticScrollerAxisStatePressed) {
            accumulated_movement_ += movement;
            if (std::abs(accumulated_movement_) > MOVEMENT_THRESHOLD) {
                state_ = KineticScrollerAxisStateFollowingFinger;
                velocity_calculator_.Reset();
                content_pos_ += movement;
                velocity_calculator_.ProcessMovement(movement);
            }
        } else {
            content_pos_ += movement;
            velocity_calculator_.ProcessMovement(movement);
        }
    }

    void UpdateTime(int delta_time)
    {
        if (deceleration_animation_.IsActive()) {
            deceleration_animation_.Update(delta_time);
            content_pos_ = deceleration_animation_.GetPosition();

            if (!deceleration_animation_.IsActive())
                state_ = KineticScrollerAxisStateIdle;
        } else {
            state_ = KineticScrollerAxisStateIdle;
        }
    }

    int GetContentPosition() const { return (int)content_pos_; }

    bool NeedTimeUpdates() const
    {
        return state_ == KineticScrollerAxisStateMovingByInertia
               && deceleration_animation_.IsActive();
    }

    KineticScrollerAxisState GetState() const { return state_; }

    private:
    void CalculateContentPosLimits()
    {
        if (content_length_ > viewport_length_)
            min_content_pos_ = -(content_length_ - viewport_length_);
        else
            min_content_pos_ = 0.0f;
    }

    int LimitOutOfBoundsMovement(int movement, int position, int min_position) const
    {
        int new_position = position + movement;

        if (new_position > 0) {
            if (bounds_behavior_ == StopAtBounds)
                return 0 - position;
            return movement / 2;
        } else if (new_position < min_position) {
            if (bounds_behavior_ == StopAtBounds)
                return min_position - position;
            return movement / 2;
        }
        return movement;
    }

    float viewport_length_;
    float content_length_;
    float content_pos_;
    float min_content_pos_;
    BoundsBehavior bounds_behavior_;
    KineticScrollerAxisState state_;
    VelocityCalculator velocity_calculator_;
    AxisDecelerationAnimation deceleration_animation_;
    int accumulated_movement_;
};

}

#endif
