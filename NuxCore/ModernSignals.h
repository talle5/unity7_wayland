#ifndef NUXCORE_MODERN_SIGNALS_H
#define NUXCORE_MODERN_SIGNALS_H

#include <algorithm>
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

namespace nux
{

class Trackable
{
public:
    Trackable() = default;
    Trackable(Trackable const&) : alive_token_(std::make_shared<bool>(true)) {}
    Trackable(Trackable&&) noexcept : alive_token_(std::make_shared<bool>(true)) {}
    Trackable& operator=(Trackable const&) { return *this; }
    Trackable& operator=(Trackable&&) noexcept { return *this; }
    virtual ~Trackable() = default;

    [[nodiscard]] std::weak_ptr<bool> TrackToken() const { return alive_token_; }

private:
    std::shared_ptr<bool> alive_token_ = std::make_shared<bool>(true);
};

class Connection
{
public:
    Connection() = default;

    explicit Connection(std::function<void()> disconnect_fn, std::function<bool()> connected_fn)
        : disconnect_fn_(std::move(disconnect_fn)),
          connected_fn_(std::move(connected_fn))
    {
    }

    void disconnect()
    {
        if (disconnect_fn_)
        {
            auto fn = std::move(disconnect_fn_);
            connected_fn_ = {};
            fn();
        }
    }

    [[nodiscard]] bool connected() const
    {
        return connected_fn_ && connected_fn_();
    }

    explicit operator bool() const { return connected(); }

private:
    std::function<void()> disconnect_fn_;
    std::function<bool()> connected_fn_;
};

namespace detail
{

template <typename Fn>
struct TrackedSlot
{
    std::weak_ptr<bool> token;
    Fn fn;

    template <typename... Args>
    decltype(auto) operator()(Args&&... args) const
    {
        return std::invoke(fn, std::forward<Args>(args)...);
    }

    template <typename... Args>
    decltype(auto) operator()(Args&&... args)
    {
        return std::invoke(fn, std::forward<Args>(args)...);
    }
};

template <typename T>
struct IsTrackedSlot : std::false_type {};

template <typename Fn>
struct IsTrackedSlot<TrackedSlot<Fn>> : std::true_type {};

template <typename T>
inline constexpr bool IsTrackedSlotV = IsTrackedSlot<std::decay_t<T>>::value;

} // namespace detail

template <typename Obj, typename Base, typename R, typename... Args>
auto MemFun(Obj* obj, R (Base::*method)(Args...))
{
    auto invoker = [obj, method](Args... args) -> R {
        return (obj->*method)(std::forward<Args>(args)...);
    };

    if constexpr (std::is_base_of_v<Trackable, std::remove_cv_t<Obj>>)
    {
        return detail::TrackedSlot<decltype(invoker)>{obj->TrackToken(), std::move(invoker)};
    }
    else
    {
        return invoker;
    }
}

template <typename Obj, typename Base, typename R, typename... Args>
auto MemFun(Obj const* obj, R (Base::*method)(Args...) const)
{
    auto invoker = [obj, method](Args... args) -> R {
        return (obj->*method)(std::forward<Args>(args)...);
    };

    if constexpr (std::is_base_of_v<Trackable, std::remove_cv_t<Obj>>)
    {
        return detail::TrackedSlot<decltype(invoker)>{obj->TrackToken(), std::move(invoker)};
    }
    else
    {
        return invoker;
    }
}

template <typename Obj, typename Base, typename R, typename... Args>
auto MemFun(Obj& obj, R (Base::*method)(Args...))
{
    return MemFun(&obj, method);
}

template <typename Obj, typename Base, typename R, typename... Args>
auto MemFun(Obj const& obj, R (Base::*method)(Args...) const)
{
    return MemFun(&obj, method);
}

template <typename Fn, typename... BoundArgs>
auto Bind(Fn&& fn, BoundArgs&&... bound_args)
{
    auto bound_tuple = std::make_tuple(std::forward<BoundArgs>(bound_args)...);

    if constexpr (detail::IsTrackedSlotV<Fn>)
    {
        auto token = fn.token;
        auto inner = std::forward<Fn>(fn).fn;
        auto wrapper = [inner = std::move(inner), bound_tuple = std::move(bound_tuple)](auto&&... call_args) mutable -> decltype(auto) {
            return std::apply(
                [&](auto&... bargs) -> decltype(auto) {
                    return std::invoke(inner, std::forward<decltype(call_args)>(call_args)..., bargs...);
                },
                bound_tuple);
        };
        return detail::TrackedSlot<decltype(wrapper)>{std::move(token), std::move(wrapper)};
    }
    else
    {
        return [inner = std::forward<Fn>(fn), bound_tuple = std::move(bound_tuple)](auto&&... call_args) mutable -> decltype(auto) {
            return std::apply(
                [&](auto&... bargs) -> decltype(auto) {
                    return std::invoke(inner, std::forward<decltype(call_args)>(call_args)..., bargs...);
                },
                bound_tuple);
        };
    }
}

template <typename Signature>
class Signal;

template <typename R, typename... Args>
class Signal<R(Args...)>
{
public:
    using Callback = std::function<R(Args...)>;
    using iterator = Connection;

    Signal() : state_(std::make_shared<State>()) {}
    Signal(Signal const&) : state_(std::make_shared<State>()) {}
    Signal(Signal&&) noexcept = default;
    Signal& operator=(Signal const&) { return *this; }
    Signal& operator=(Signal&&) noexcept = default;
    ~Signal() = default;

    template <typename Fn>
    Connection connect(Fn&& fn)
    {
        std::size_t const id = state_->next_id++;
        auto alive = std::make_shared<bool>(true);

        if constexpr (detail::IsTrackedSlotV<Fn>)
        {
            auto token = fn.token;
            Callback cb = std::forward<Fn>(fn).fn;
            state_->slots.push_back(Slot{id, std::move(cb), std::move(token), alive});
        }
        else
        {
            Callback cb = std::forward<Fn>(fn);
            state_->slots.push_back(Slot{id, std::move(cb), std::nullopt, alive});
        }

        std::weak_ptr<State> weak_state = state_;
        std::weak_ptr<bool> weak_alive = alive;

        return Connection(
            [weak_state, id]() {
                if (auto st = weak_state.lock())
                {
                    std::erase_if(st->slots, [id](Slot const& s) { return s.id == id; });
                }
            },
            [weak_state, weak_alive]() {
                return !weak_state.expired() && !weak_alive.expired();
            });
    }

    void emit(Args... args) const
    {
        if (!state_)
        {
            return;
        }

        std::erase_if(state_->slots, [](Slot const& s) {
            return s.token.has_value() && s.token->expired();
        });

        auto snapshot = state_->slots;
        for (auto const& slot : snapshot)
        {
            if (slot.alive && slot.callback && (!slot.token.has_value() || !slot.token->expired()))
            {
                slot.callback(args...);
            }
        }
    }

    void operator()(Args... args) const
    {
        emit(args...);
    }

    void clear()
    {
        if (state_)
        {
            state_->slots.clear();
        }
    }

    [[nodiscard]] bool empty() const
    {
        return !state_ || state_->slots.empty();
    }

    [[nodiscard]] std::size_t size() const
    {
        return state_ ? state_->slots.size() : 0;
    }

private:
    struct Slot
    {
        std::size_t id = 0;
        Callback callback;
        std::optional<std::weak_ptr<bool>> token;
        std::shared_ptr<bool> alive;
    };

    struct State
    {
        std::size_t next_id = 1;
        std::vector<Slot> slots;
    };

    std::shared_ptr<State> state_;
};

template <typename Signature>
using SimpleSignal = Signal<Signature>;

} // namespace nux

#endif // NUXCORE_MODERN_SIGNALS_H
