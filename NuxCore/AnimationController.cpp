

#include "AnimationController.h"
#include "../NuxCore/NuxCore.h"
#include "Animation.h"

#include <algorithm>
#include <sigc++/functors/mem_fun.h>

namespace na = nux::animation;
namespace
{

na::Controller *controller_instance = nullptr;
}

na::TickSource::~TickSource() = default;

na::Controller *na::Controller::Instance() { return controller_instance; }

na::Controller::Controller()
{
    if (controller_instance) {
        nuxDebugMsg("Multiple animation controllers created.");
    } else {
        controller_instance = this;
    }
}

na::Controller::~Controller()
{
    if (controller_instance == this) {
        controller_instance = nullptr;
    }
}

struct na::AnimationController::Impl {

    void Add(Animation *anim)
    {

        Animations::iterator end = animations_.end();
        Animations::iterator i   = std::find(animations_.begin(), end, anim);
        if (i == end) {
            animations_.push_back(anim);
        }
    }

    void Remove(Animation *anim)
    {

        Animations::iterator end = animations_.end();
        Animations::iterator i   = std::find(animations_.begin(), end, anim);
        if (i != end) {
            animations_.erase(i);
        }
    }

    [[nodiscard]] bool HasRunningAnimations() const
    {
        auto end = animations_.end();
        auto it  = std::find_if(animations_.begin(), end, [](Animations::value_type item) {
            return item->CurrentState() == Animation::Running;
        });

        return it != end;
    }

    void Tick(long long tick)
    {
        ticking_ = true;

        int ms_since_last_tick = static_cast<int>((tick - last_tick_) / 1000);
        last_tick_             = tick;
        for (auto &animation : animations_) {

            if (do_not_tick_.empty() || do_not_tick_.find(animation) == do_not_tick_.end()) {
                animation->Advance(ms_since_last_tick);
            }
        }

        ticking_ = false;

        for (auto &i : pending_) {
            if (i.second)
                Add(i.first);
            else
                Remove(i.first);
        }
        pending_.clear();
        do_not_tick_.clear();
    }

    long long last_tick_{};
    using Animations = std::vector<Animation *>;
    Animations animations_;
    using AnimationActions = std::vector<std::pair<Animation *, bool> >;
    AnimationActions pending_;
    bool ticking_{};

    using DoNotTickActions = std::set<Animation *>;
    DoNotTickActions do_not_tick_;
};

na::AnimationController::AnimationController(na::TickSource &tick_source) : pimpl(new Impl)
{
    tick_source.tick.connect([this](auto const&...args) {
        na::AnimationController::OnTick(args...);
    })... args)
    { na::AnimationController::OnTick(args...); });
}

na::AnimationController::~AnimationController() { delete pimpl; }

void na::AnimationController::OnTick(long long tick) { pimpl->Tick(tick); }

void na::AnimationController::AddAnimation(na::Animation *animation)
{
    if (pimpl->ticking_) {
        pimpl->pending_.emplace_back(animation, true);
    } else {
        pimpl->Add(animation);
    }
}

void na::AnimationController::RemoveAnimation(na::Animation *animation)
{
    if (pimpl->ticking_) {
        pimpl->pending_.emplace_back(animation, false);
        pimpl->do_not_tick_.insert(animation);
    } else {
        pimpl->Remove(animation);
    }
}

bool na::AnimationController::HasRunningAnimations() const
{ return pimpl->HasRunningAnimations(); }
