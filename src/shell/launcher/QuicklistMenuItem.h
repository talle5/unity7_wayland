#pragma once

#include <functional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

#include "nux/core/Color.h"
#include "nux/core/Geometry.h"
#include "nux/graphics/GraphicsEngine.h"

namespace unity {

template <class... Ts>
struct Overloaded : Ts... {
    using Ts::operator()...;
};

struct QuicklistLabel {
    std::string text;
    bool enabled = true;
};

struct QuicklistCheck {
    std::string text;
    bool checked = false;
    bool enabled = true;
};

struct QuicklistRadio {
    std::string text;
    bool active = false;
    bool enabled = true;
};

struct QuicklistSeparator {};

struct QuicklistMenuItem {
    using Variant =
        std::variant<QuicklistLabel, QuicklistCheck, QuicklistRadio, QuicklistSeparator>;

    Variant data = QuicklistSeparator{};
    bool visible = true;
    std::function<void()> activated;

    [[nodiscard]] bool IsSeparator() const {
        return std::holds_alternative<QuicklistSeparator>(data);
    }

    [[nodiscard]] bool IsEnabled() const {
        return std::visit(Overloaded{
                              [](QuicklistSeparator const&) { return false; },
                              [](auto const& item) { return item.enabled; },
                          },
                          data);
    }

    [[nodiscard]] bool IsSelectable() const {
        return visible && IsEnabled();
    }

    [[nodiscard]] std::string_view Label() const {
        return std::visit(Overloaded{
                              [](QuicklistSeparator const&) -> std::string_view { return {}; },
                              [](auto const& item) -> std::string_view { return item.text; },
                          },
                          data);
    }

    [[nodiscard]] bool HasIndicator() const {
        return std::holds_alternative<QuicklistCheck>(data) ||
               std::holds_alternative<QuicklistRadio>(data);
    }

    void Activate() const {
        if (IsEnabled() && activated) {
            activated();
        }
    }

    void Draw(nux::GraphicsEngine& gfx, nux::Geometry const& geo, bool selected) const {
        if (IsSeparator()) {
            gfx.QRP_Color(geo.x + 6, geo.y + geo.height / 2, geo.width - 12, 1,
                          nux::RGBA(1.0f, 1.0f, 1.0f, 0.20f));
            return;
        }

        bool const enabled = IsEnabled();
        if (selected && enabled) {
            gfx.QRP_RoundedRect(geo.x, geo.y, geo.width, geo.height, kCornerRadius,
                                nux::RGBA(1.0f, 1.0f, 1.0f, 0.96f));
        }

        nux::RGBA const fg = (selected && enabled) ? nux::RGBA(0.08f, 0.08f, 0.08f, 0.98f)
                                                   : (enabled ? nux::RGBA(1.0f, 1.0f, 1.0f, 0.98f)
                                                              : nux::RGBA(1.0f, 1.0f, 1.0f, 0.42f));

        std::visit(Overloaded{
                       [&](QuicklistCheck const& check) {
                           if (!check.checked) {
                               return;
                           }
                           int const cx = geo.x + 8;
                           int const cy = geo.y + geo.height / 2;
                           gfx.QRP_Color(cx - 2, cy, 2, 2, fg);
                           gfx.QRP_Color(cx, cy + 1, 2, 2, fg);
                           gfx.QRP_Color(cx + 2, cy - 2, 2, 4, fg);
                       },
                       [&](QuicklistRadio const& radio) {
                           if (!radio.active) {
                               return;
                           }
                           gfx.QRP_RoundedRect(geo.x + 7, geo.y + (geo.height - 6) / 2, 6, 6, 3.0f,
                                               fg);
                       },
                       [](auto const&) {},
                   },
                   data);

        std::string_view const label = Label();
        if (gfx.IsFontLoaded() && !label.empty()) {
            float const tx = static_cast<float>(geo.x + (HasIndicator() ? kIndentWithMark : 14));
            float const ty = static_cast<float>(geo.y) +
                             (static_cast<float>(geo.height) - gfx.GetFontHeight()) * 0.5f;
            gfx.DrawText(std::string(label), tx, ty, fg);
        }
    }

private:
    static constexpr float kCornerRadius = 3.0f;
    static constexpr int kIndentWithMark = 20;
};

class QuicklistBuilder {
public:
    QuicklistBuilder& Label(std::string text, std::function<void()> on_activate = {},
                            bool enabled = true) {
        items_.push_back({QuicklistLabel{std::move(text), enabled}, true, std::move(on_activate)});
        return *this;
    }

    QuicklistBuilder& Check(std::string text, bool checked, std::function<void()> on_activate = {},
                            bool enabled = true) {
        items_.push_back(
            {QuicklistCheck{std::move(text), checked, enabled}, true, std::move(on_activate)});
        return *this;
    }

    QuicklistBuilder& Radio(std::string text, bool active, std::function<void()> on_activate = {},
                            bool enabled = true) {
        items_.push_back(
            {QuicklistRadio{std::move(text), active, enabled}, true, std::move(on_activate)});
        return *this;
    }

    QuicklistBuilder& Separator() {
        items_.push_back({QuicklistSeparator{}, true, {}});
        return *this;
    }

    [[nodiscard]] std::vector<QuicklistMenuItem> Build() {
        return std::move(items_);
    }

private:
    std::vector<QuicklistMenuItem> items_;
};

}  // namespace unity
