#ifndef NUXCORE_MODERN_SIGNALS_H
#define NUXCORE_MODERN_SIGNALS_H

#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace nux {

struct Trackable {
    virtual ~Trackable() = default;
    [[nodiscard]] std::weak_ptr<bool> TrackToken() const {
        return alive_;
    }

private:
    std::shared_ptr<bool> alive_ = std::make_shared<bool>(true);
};

class Connection {
public:
    Connection() = default;
    explicit Connection(std::weak_ptr<bool> active) : active_(std::move(active)) {}

    void disconnect() {
        if (auto p = active_.lock())
            *p = false;
        active_.reset();
    }

    [[nodiscard]] bool connected() const {
        auto p = active_.lock();
        return p && *p;
    }

    explicit operator bool() const {
        return connected();
    }

private:
    std::weak_ptr<bool> active_;
};

template <typename Obj, typename Base, typename R, typename... Args>
auto MemFun(Obj* obj, R (Base::*method)(Args...)) {
    if constexpr (std::is_base_of_v<Trackable, std::remove_cv_t<Obj>>) {
        return [obj, method, tok = obj->TrackToken()](Args... args) {
            if (!tok.expired())
                (obj->*method)(std::forward<Args>(args)...);
        };
    } else {
        return [obj, method](Args... args) { (obj->*method)(std::forward<Args>(args)...); };
    }
}

template <typename Obj, typename Base, typename R, typename... Args>
auto MemFun(Obj const* obj, R (Base::*method)(Args...) const) {
    if constexpr (std::is_base_of_v<Trackable, std::remove_cv_t<Obj>>) {
        return [obj, method, tok = obj->TrackToken()](Args... args) {
            if (!tok.expired())
                (obj->*method)(std::forward<Args>(args)...);
        };
    } else {
        return [obj, method](Args... args) { (obj->*method)(std::forward<Args>(args)...); };
    }
}

template <typename Signature>
class Signal;

template <typename R, typename... Args>
class Signal<R(Args...)> {
public:
    Signal() = default;
    Signal(Signal const&) = delete;
    Signal& operator=(Signal const&) = delete;
    Signal(Signal&&) noexcept = default;
    Signal& operator=(Signal&&) noexcept = default;

    template <typename Fn>
    Connection connect(Fn&& fn) {
        auto active = std::make_shared<bool>(true);
        slots_.push_back({active, std::forward<Fn>(fn)});
        return Connection(active);
    }

    void emit(Args const&... args) const {
        ++depth_;
        for (std::size_t i = 0, n = slots_.size(); i < n; ++i)
            if (*slots_[i].active)
                slots_[i].cb(args...);
        if (--depth_ == 0)
            std::erase_if(slots_, [](Slot const& s) { return !*s.active; });
    }

    void operator()(Args const&... args) const {
        emit(args...);
    }

    void clear() {
        for (auto& s : slots_)
            *s.active = false;
        if (depth_ == 0)
            slots_.clear();
    }

    [[nodiscard]] bool empty() const {
        return size() == 0;
    }
    [[nodiscard]] std::size_t size() const {
        std::size_t n = 0;
        for (auto const& s : slots_)
            n += *s.active ? 1 : 0;
        return n;
    }

private:
    struct Slot {
        std::shared_ptr<bool> active;
        std::function<R(Args...)> cb;
    };
    mutable std::vector<Slot> slots_;
    mutable std::size_t depth_ = 0;
};

template <typename Signature>
using SimpleSignal = Signal<Signature>;

}  // namespace nux

#endif  // NUXCORE_MODERN_SIGNALS_H
