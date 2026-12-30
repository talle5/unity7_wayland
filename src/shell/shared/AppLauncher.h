#pragma once

#include <systemd/sd-bus.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace unity::shell {

namespace detail {

inline std::atomic<uint64_t> g_unit_seq{0};

inline std::vector<std::string> SplitCommand(std::string const& cmd) {
    std::vector<std::string> out;
    std::string cur;
    bool in_single = false;
    bool in_double = false;
    bool escaped = false;

    for (char c : cmd) {
        if (escaped) {
            cur.push_back(c);
            escaped = false;
            continue;
        }
        if (c == '\\' && !in_single) {
            escaped = true;
            continue;
        }
        if (c == '\'' && !in_double) {
            in_single = !in_single;
            continue;
        }
        if (c == '"' && !in_single) {
            in_double = !in_double;
            continue;
        }
        if (std::isspace(static_cast<unsigned char>(c)) && !in_single && !in_double) {
            if (!cur.empty()) {
                out.push_back(std::move(cur));
                cur.clear();
            }
            continue;
        }
        cur.push_back(c);
    }

    if (!cur.empty()) {
        out.push_back(std::move(cur));
    }
    return out;
}

inline std::string SanitizeUnitToken(std::string const& raw) {
    std::string base = std::filesystem::path(raw).filename().string();
    std::string out;
    out.reserve(std::min<std::size_t>(base.size(), 32));
    for (unsigned char c : base) {
        if (out.size() >= 32) {
            break;
        }
        if (std::isalnum(c) || c == '.' || c == '_' || c == '-') {
            out.push_back(static_cast<char>(c));
        } else {
            out.push_back('_');
        }
    }
    return out.empty() ? "app" : out;
}

inline std::string ResolveExecutable(std::string const& exe) {
    if (exe.find('/') != std::string::npos) {
        return exe;
    }
    char const* path_env = std::getenv("PATH");
    if (!path_env || !*path_env) {
        return exe;
    }
    std::string_view remaining(path_env);
    while (!remaining.empty()) {
        auto const sep = remaining.find(':');
        std::string_view dir =
            (sep == std::string_view::npos) ? remaining : remaining.substr(0, sep);
        if (!dir.empty()) {
            std::string candidate = std::string(dir) + "/" + exe;
            if (access(candidate.c_str(), X_OK) == 0) {
                return candidate;
            }
        }
        if (sep == std::string_view::npos) {
            break;
        }
        remaining.remove_prefix(sep + 1);
    }
    return exe;
}

inline int AppendStringProperty(sd_bus_message* m, char const* name, char const* value) {
    return sd_bus_message_append(m, "(sv)", name, "s", value);
}

}  // namespace detail

inline void LaunchViaSystemd(std::vector<std::string> const& args,
                             std::string const& description = {}) {
    if (args.empty() || args[0].empty()) {
        return;
    }

    std::string const token = detail::SanitizeUnitToken(args[0]);
    uint64_t const seq = detail::g_unit_seq.fetch_add(1, std::memory_order_relaxed) + 1;
    std::string const unit_name = "app-unity-" + token + "-" + std::to_string(getpid()) + "-" +
                                  std::to_string(seq) + ".service";
    std::string const desc = description.empty() ? token : description;
    std::string const resolved_exe = detail::ResolveExecutable(args[0]);

    std::cout << "[Unity-Systemd] Launching " << unit_name << ": " << resolved_exe << std::endl;

    sd_bus* bus = nullptr;
    int r = sd_bus_open_user(&bus);
    if (r < 0) {
        std::cerr << "[Unity-Systemd] sd_bus_open_user failed: " << strerror(-r) << std::endl;
        return;
    }

    sd_bus_message* msg = nullptr;
    r = sd_bus_message_new_method_call(bus, &msg, "org.freedesktop.systemd1",
                                       "/org/freedesktop/systemd1",
                                       "org.freedesktop.systemd1.Manager", "StartTransientUnit");
    if (r >= 0) {
        r = sd_bus_message_append(msg, "ss", unit_name.c_str(), "fail");
    }
    // Properties: a(sv)
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'a', "(sv)");
    }
    if (r >= 0) {
        r = detail::AppendStringProperty(msg, "Description", desc.c_str());
    }
    if (r >= 0) {
        r = detail::AppendStringProperty(msg, "Slice", "app.slice");
    }
    if (r >= 0) {
        r = detail::AppendStringProperty(msg, "CollectMode", "inactive-or-failed");
    }

    // Environment: ("Environment", "as", [...])
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'r', "sv");
    }
    if (r >= 0) {
        r = sd_bus_message_append(msg, "s", "Environment");
    }
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'v', "as");
    }
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'a', "s");
    }
    static constexpr std::array<char const*, 7> kForwardedEnv = {
        "WAYLAND_DISPLAY", "XCURSOR_THEME",   "XCURSOR_SIZE",    "XDG_CURRENT_DESKTOP",
        "GDK_BACKEND",     "QT_QPA_PLATFORM", "SDL_VIDEODRIVER",
    };
    for (char const* name : kForwardedEnv) {
        if (r < 0) {
            break;
        }
        if (char const* val = std::getenv(name); val && *val) {
            std::string kv = std::string(name) + "=" + val;
            r = sd_bus_message_append(msg, "s", kv.c_str());
        }
    }
    if (r >= 0) {
        r = sd_bus_message_append(msg, "s", "XDG_SESSION_TYPE=wayland");
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // a
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // v
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // r
    }

    // ExecStart: ("ExecStart", "a(sasb)", [(resolved_exe, args, false)])
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'r', "sv");
    }
    if (r >= 0) {
        r = sd_bus_message_append(msg, "s", "ExecStart");
    }
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'v', "a(sasb)");
    }
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'a', "(sasb)");
    }
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'r', "sasb");
    }
    if (r >= 0) {
        r = sd_bus_message_append(msg, "s", resolved_exe.c_str());
    }
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'a', "s");
    }
    for (auto const& arg : args) {
        if (r < 0) {
            break;
        }
        r = sd_bus_message_append(msg, "s", arg.c_str());
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // as
    }
    if (r >= 0) {
        r = sd_bus_message_append(msg, "b", 0);  // ignore_failure = false
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // r (sasb)
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // a
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // v
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // r (sv)
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);  // a (sv)
    }
    // Aux units: a(sa(sv))
    if (r >= 0) {
        r = sd_bus_message_open_container(msg, 'a', "(sa(sv))");
    }
    if (r >= 0) {
        r = sd_bus_message_close_container(msg);
    }

    if (r >= 0) {
        sd_bus_error err = SD_BUS_ERROR_NULL;
        r = sd_bus_call(bus, msg, 0, &err, nullptr);
        if (r < 0) {
            std::cerr << "[Unity-Systemd] StartTransientUnit failed: "
                      << (err.message ? err.message : strerror(-r)) << std::endl;
        }
        sd_bus_error_free(&err);
    } else {
        std::cerr << "[Unity-Systemd] Failed to build D-Bus message: " << strerror(-r) << std::endl;
    }

    sd_bus_message_unref(msg);
    sd_bus_unref(bus);
}

inline void LaunchCommandViaSystemd(std::string const& cmd, std::string const& description = {}) {
    auto const args = detail::SplitCommand(cmd);
    if (args.empty()) {
        return;
    }
    LaunchViaSystemd(args, description);
}

}  // namespace unity::shell
