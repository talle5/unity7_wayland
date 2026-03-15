

#include <cmath>

namespace nux
{

class EasingCurve
{
    public:
    enum class Type {
        Linear,
        InQuad,
        OutQuad,
        InOutQuad,
        BackEaseIn,
        BackEaseOut,
        BackEaseInOut,
        BounceIn,
        BounceOut,
        BounceInOut,
        ExpoEaseIn,
        ExpoEaseOut
    };

    using EasingFunction = double (*)(double);

    explicit EasingCurve(Type type = Type::Linear);

    double ValueForProgress(double progress);

    private:
    EasingFunction func_;
};

inline double linear(double progress) { return progress; }

inline double in_quad(double progress) { return progress * progress; }

inline double reverse(double progress, EasingCurve::EasingFunction func)
{

    progress = 1 - progress;
    return 1 - func(progress);
}

inline double in_out(double progress, EasingCurve::EasingFunction func)
{
    if (progress > 0.5) {
        double out_progress = 1 - (progress - 0.5) * 2;
        return 1 - (func(out_progress) / 2);
    } else {
        double in_progress = progress * 2;
        return func(in_progress) / 2;
    }
}

inline double out_quad(double progress) { return reverse(progress, in_quad); }

inline double in_out_quad(double progress) { return in_out(progress, in_quad); }

inline double back_ease_in(double progress)
{

    const double overshoot = 1.70158;
    return (((overshoot + 1) * progress * progress * progress)
            - (overshoot * progress * progress));
}

inline double back_ease_out(double progress) { return reverse(progress, back_ease_in); }

inline double back_ease_in_out(double progress) { return in_out(progress, back_ease_in); }

inline double bounce_in(double progress)
{
    if (progress < (1 / 2.75)) {
        return 7.5625 * progress * progress;
    } else if (progress < (2 / 2.75)) {
        progress -= (1.5 / 2.75);
        return 7.5625 * progress * progress + 0.75;
    } else if (progress < (2.5 / 2.75)) {
        progress -= (2.25 / 2.75);
        return 7.5625 * progress * progress + 0.9375;
    } else {
        progress -= (2.625 / 2.75);
        return 7.5625 * progress * progress + 0.984375;
    }
}

inline double bounce_out(double progress) { return reverse(progress, bounce_in); }

inline double bounce_in_out(double progress) { return in_out(progress, bounce_out); }

inline double expo_ease_in(double progress)
{ return (progress == 0) ? 0.0 : 1.0 * std::pow(2, 10 * (progress / 1.0 - 1)) + 0.0; }

inline double expo_ease_out(double progress) { return reverse(progress, expo_ease_in); }

inline EasingCurve::EasingFunction GetEasingFunction(EasingCurve::Type type)
{
    switch (type) {
    case EasingCurve::Type::InQuad:
        return in_quad;
    case EasingCurve::Type::OutQuad:
        return out_quad;
    case EasingCurve::Type::InOutQuad:
        return in_out_quad;
    case EasingCurve::Type::BackEaseIn:
        return back_ease_in;
    case EasingCurve::Type::BackEaseOut:
        return back_ease_out;
    case EasingCurve::Type::BackEaseInOut:
        return back_ease_in_out;
    case EasingCurve::Type::BounceIn:
        return bounce_in;
    case EasingCurve::Type::BounceOut:
        return bounce_out;
    case EasingCurve::Type::BounceInOut:
        return bounce_in_out;
    case EasingCurve::Type::ExpoEaseIn:
        return expo_ease_in;
    case EasingCurve::Type::ExpoEaseOut:
        return expo_ease_out;
    case EasingCurve::Type::Linear:
    default:
        return linear;
    }
}

inline EasingCurve::EasingCurve(Type type) : func_(GetEasingFunction(type)) {}

inline double EasingCurve::ValueForProgress(double progress)
{
    if (progress <= 0)
        return 0;
    if (progress >= 1)
        return 1;

    return func_(progress);
}

}
