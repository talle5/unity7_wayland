

#ifndef NUX_VELOCITY_CALCULATOR_H
#define NUX_VELOCITY_CALCULATOR_H

#include <cstdint>
#include <glib.h>

namespace nux
{


class VelocityCalculator
{
    public:
    VelocityCalculator() { Reset(); }

    void ProcessMovement(int movement)
    {
        if (samples_read_ == -1) {
            samples_read_ = samples_write_;
        } else if (samples_read_ == samples_write_) {

            samples_read_ = (samples_read_ + 1) % MAX_SAMPLES;
        }

        samples_[samples_write_].mov  = movement;
        samples_[samples_write_].time = g_get_monotonic_time() / 1000;
        samples_write_                = (samples_write_ + 1) % MAX_SAMPLES;
    }

    float CalculateVelocity() const
    {
        if (NumSamples() < 2)
            return 0.0f;

        int last_index;
        if (samples_write_ == 0)
            last_index = MAX_SAMPLES - 1;
        else
            last_index = samples_write_ - 1;

        int64_t curr_time = samples_[last_index].time;

        int total_time     = 0;
        int total_distance = 0;

        int sample_index      = (samples_read_ + 1) % MAX_SAMPLES;
        int64_t previous_time = samples_[samples_read_].time;
        while (sample_index != samples_write_) {

            if (curr_time - samples_[sample_index].time <= AGE_OLDEST_SAMPLE) {
                int delta_time  = samples_[sample_index].time - previous_time;
                total_distance += samples_[sample_index].mov;
                total_time     += delta_time;
            }

            previous_time = samples_[sample_index].time;
            sample_index  = (sample_index + 1) % MAX_SAMPLES;
        }

        if (total_time == 0)
            return 0.0f;
        return float(total_distance) / float(total_time);
    }

    void Reset()
    {
        samples_read_  = -1;
        samples_write_ = 0;
    }

    static constexpr int MAX_SAMPLES       = 10;
    static constexpr int AGE_OLDEST_SAMPLE = 200;

    private:
    int NumSamples() const
    {
        if (samples_read_ == -1) {
            return 0;
        } else {
            if (samples_write_ == 0) {
                return MAX_SAMPLES - samples_read_;
            } else if (samples_write_ == samples_read_)
                return MAX_SAMPLES;
            else if (samples_write_ < samples_read_)
                return (MAX_SAMPLES - samples_read_) + samples_write_;
            else
                return samples_write_ - samples_read_;
        }
    }

    struct Sample {
        int mov;
        int64_t time;
    };

    Sample samples_[MAX_SAMPLES];
    int samples_read_  = -1;
    int samples_write_ = 0;
};

}
#endif
