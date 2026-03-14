#pragma once
#include <functional>
#include <vector>

namespace nux
{

template <typename T> class Property
{
    public:
    using Callback = std::function<void(T const &)>;

    Property() : value_() {}
    Property(T const &initial) : value_(initial) {}

    // O substituto do SimpleSignal
    struct {
        std::vector<Callback> callbacks;
        void connect(Callback cb) { callbacks.push_back(cb); }
    } changed;

    // Getter
    [[nodiscard]] T const &Get() const { return value_; }
    operator T() const { return value_; }
    T operator()() const { return value_; }

    // Setter
    T operator=(T const &val)
    {
        if (value_ != val) {
            value_ = val;
            for (auto &cb : changed.callbacks)
                cb(value_);
        }
        return value_;
    }
    void SetSetter(T func) { value_ = func; }

    private:
    T value_;
};

template <typename Args> class SimpleSignal; // Forward declaration

template <typename R, typename... Args>
class SimpleSignal<R(Args...)> {
public:
    using Callback = std::function<R(Args...)>;

    void connect(Callback cb) { callbacks.push_back(cb); }

    void emit(Args... args) const {
        for (auto const& cb : callbacks) cb(args...);
    }

private:
    std::vector<Callback> callbacks;
};
} // namespace nux
