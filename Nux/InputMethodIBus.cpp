

#include "Events.h"
#include "NuxCore.h"
#include "NuxCore/Logger.h"

#include "Rect.h"
#include <cstring>
#include <gio/gio.h>
#include <glib-object.h>
#include <glib.h>
#include <glibconfig.h>
#include <ibus.h>
#include <pango/pango-attributes.h>
#include <string>

#include "InputMethodIBus.h"

namespace nux
{
namespace
{
DECLARE_LOGGER(logger, "nux.inputmethod.ibus");
}
std::vector<Event> IBusIMEContext::hotkeys_;

IBusBus *IBusIMEContext::bus_ = nullptr;

IBusIMEContext::IBusIMEContext(TextEntry *text_entry)
    : text_entry_(text_entry), context_(nullptr), cancellable_(g_cancellable_new())
      
{

    if (!G_OBJECT(bus_)) {
        ibus_init();
        bus_ = ibus_bus_new();
        g_object_add_weak_pointer(G_OBJECT(bus_), reinterpret_cast<gpointer *>(&bus_));
    } else {
        g_object_ref(bus_);
    }


    g_signal_connect(bus_, "connected", G_CALLBACK(OnConnected_), this);
    g_signal_connect(bus_, "disconnected", G_CALLBACK(OnDisconnected_), this);

    if (ibus_bus_is_connected(bus_)) {
        CreateContext();
    } else {
        LOG_WARN(logger) << "Impossible to connect to connect to ibus";
    }
}

IBusIMEContext::~IBusIMEContext()
{
    DestroyContext();
    g_signal_handlers_disconnect_by_data(bus_, this);
    g_object_unref(cancellable_);
    g_object_unref(bus_);
}

void IBusIMEContext::Focus()
{
    if (is_focused_)
        return;
    is_focused_ = true;

    if (context_)
        ibus_input_context_focus_in(context_);
}

void IBusIMEContext::Blur()
{
    if (!is_focused_)
        return;

    is_focused_ = false;

    if (context_)
        ibus_input_context_focus_out(context_);
}

void IBusIMEContext::Reset()
{
    if (context_)
        ibus_input_context_reset(context_);
}

bool IBusIMEContext::FilterKeyEvent(const KeyEvent &event)
{
    guint keyval = event.key_sym();



    if (context_) {
        guint modifiers = 0;

        if (event.flags() & IBUS_IGNORED_MASK)
            return false;

        if (event.type() == EVENT_KEY_UP)
            modifiers |= IBUS_RELEASE_MASK;

        if (event.IsShiftDown())
            modifiers |= IBUS_SHIFT_MASK;
        if (event.IsControlDown())
            modifiers |= IBUS_CONTROL_MASK;
        if (event.IsAltDown())
            modifiers |= IBUS_MOD1_MASK;
        if (event.IsCapsLockDown())
            modifiers |= IBUS_LOCK_MASK;

        ibus_input_context_process_key_event_async(
            context_, keyval, event.key_code() - 8, modifiers, -1, cancellable_,
            reinterpret_cast<GAsyncReadyCallback>(ProcessKeyEventDone),
            new ProcessKeyEventData(this, event));

        return true;
    }
    return false;
}

void IBusIMEContext::SetSurrounding(const std::wstring & , int )
{

}

void IBusIMEContext::CreateContext()
{
    nuxAssert(bus_ != nullptr);
    nuxAssert(ibus_bus_is_connected(bus_));

    if (!(context_ = ibus_bus_create_input_context(bus_, "nux"))) {
        LOG_WARN(logger) << "Cannot create InputContext";
        return;
    }

    g_cancellable_reset(cancellable_);
    text_entry_->ime_active_ = false;


    g_signal_connect(context_, "commit-text", G_CALLBACK(OnCommitText_), this);
    g_signal_connect(context_, "update-preedit-text", G_CALLBACK(OnUpdatePreeditText_), this);
    g_signal_connect(context_, "show-preedit-text", G_CALLBACK(OnShowPreeditText_), this);
    g_signal_connect(context_, "hide-preedit-text", G_CALLBACK(OnHidePreeditText_), this);
    g_signal_connect(context_, "enabled", G_CALLBACK(OnEnable_), this);
    g_signal_connect(context_, "disabled", G_CALLBACK(OnDisable_), this);
    g_signal_connect(context_, "destroy", G_CALLBACK(OnDestroy_), this);

    guint32 caps = IBUS_CAP_PREEDIT_ | IBUS_CAP_FOCUS;
    ibus_input_context_set_capabilities(context_, caps);

    if (is_focused_)
        ibus_input_context_focus_in(context_);

    UpdateCursorLocation();

    if (IBusConfig *bus_conf = ibus_bus_get_config(bus_)) {
        g_signal_handlers_disconnect_by_func(bus_conf,
                                             reinterpret_cast<gpointer>(OnConfigChanged_), this);
        g_signal_connect(bus_conf, "value-changed", G_CALLBACK(OnConfigChanged_), this);
    }

    UpdateHotkeys();
}

void IBusIMEContext::DestroyContext()
{
    LOG_DEBUG(logger) << "Destroy context";

    if (ibus_bus_is_connected(bus_)) {
        if (IBusConfig *bus_conf = ibus_bus_get_config(bus_))
            g_signal_handlers_disconnect_by_data(bus_conf, this);
    }

    if (!context_)
        return;

    text_entry_->ResetPreedit();
    ibus_proxy_destroy(reinterpret_cast<IBusProxy *>(context_));
    nuxAssert(!context_);
}

bool IBusIMEContext::IsConnected() const { return context_; }

void IBusIMEContext::UpdateCursorLocation()
{
    nux::Rect strong, weak;
    text_entry_->GetCursorRects(&strong, &weak);


    nux::Geometry geo = text_entry_->GetAbsoluteGeometry();


    nux::Geometry window_geo = nux::GraphicsEngine::GetPtr().GetWindowGeometry();

    ibus_input_context_set_cursor_location(context_, geo.x + window_geo.x + strong.x,
                                           geo.y + window_geo.y, 0, geo.height);
}

void IBusIMEContext::OnConnected(IBusBus * )
{
    LOG_DEBUG(logger) << "Connected";

    if (ibus_bus_is_connected(bus_)) {
        DestroyContext();
        CreateContext();
    }
}

void IBusIMEContext::OnDisconnected(IBusBus * )
{
    LOG_DEBUG(logger) << "Disconnected";

    hotkeys_.clear();
    DestroyContext();
}

void IBusIMEContext::OnConfigChanged(IBusConfig * , gchar *section, gchar *name,
                                     GVariant * )
{
    if (g_strcmp0(section, "general/hotkey") == 0) {
        if (g_strcmp0(name, "trigger") == 0)
            UpdateHotkeys();
    }
}

void IBusIMEContext::OnCommitText(IBusInputContext * , IBusText *text)
{
    LOG_DEBUG(logger) << "Text committed " << text->text;

    text_entry_->DeleteSelection();

    if (text->text) {
        int cursor = text_entry_->cursor_;
        std::string new_text(text_entry_->GetText());
        std::string commit_text(text->text);
        new_text.insert(cursor, commit_text);

        text_entry_->SetText(new_text.c_str());
        text_entry_->SetCursor(cursor + commit_text.length());
        UpdateCursorLocation();
    }
}

void IBusIMEContext::OnUpdatePreeditText(IBusInputContext * , IBusText *text,
                                         guint , bool visible)
{
    LOG_DEBUG(logger) << "Preedit Update";
    nuxAssert(IBUS_IS_(text));

    if (text_entry_->preedit_.empty())
        UpdateCursorLocation();

    if (visible) {
        IBusAttrList *attrs = text->attrs;
        if (attrs) {
            PangoAttrList *preedit_attrs = pango_attr_list_new();
            int i                        = 0;
            while (true) {
                IBusAttribute *attr = ibus_attr_list_get(attrs, i++);
                PangoAttribute *pango_attr;
                if (!attr)
                    break;
                switch (attr->type) {
                case IBUS_ATTR_TYPE_UNDERLINE:
                    pango_attr = pango_attr_underline_new((PangoUnderline)attr->value);
                    break;
                case IBUS_ATTR_TYPE_FOREGROUND:
                    pango_attr = pango_attr_foreground_new(((attr->value & 0xff0000) >> 8) | 0xff,
                                                           ((attr->value & 0x00ff00)) | 0xff,
                                                           ((attr->value & 0x0000ff) << 8) | 0xff);
                    break;
                case IBUS_ATTR_TYPE_BACKGROUND:
                    pango_attr = pango_attr_background_new(((attr->value & 0xff0000) >> 8) | 0xff,
                                                           ((attr->value & 0x00ff00)) | 0xff,
                                                           ((attr->value & 0x0000ff) << 8) | 0xff);
                    break;
                default:
                    continue;
                }
                pango_attr->start_index
                    = g_utf8_offset_to_pointer(text->text, attr->start_index) - text->text;
                pango_attr->end_index
                    = g_utf8_offset_to_pointer(text->text, attr->end_index) - text->text;
                pango_attr_list_insert(preedit_attrs, pango_attr);
            }
            if (text_entry_->preedit_attrs_) {
                pango_attr_list_unref(text_entry_->preedit_attrs_);
                text_entry_->preedit_attrs_ = nullptr;
            }
            text_entry_->preedit_attrs_ = preedit_attrs;
        }
        if (text->text) {
            std::string preedit(text->text);
            text_entry_->preedit_        = preedit;
            text_entry_->preedit_cursor_ = preedit.length();
            text_entry_->QueueRefresh(true, true);
        }
    } else {
        OnHidePreeditText(context_);
    }
}

void IBusIMEContext::OnShowPreeditText(IBusInputContext * )
{ LOG_DEBUG(logger) << "Show preedit"; }

void IBusIMEContext::OnHidePreeditText(IBusInputContext * )
{
    LOG_DEBUG(logger) << "Hide preedit";

    text_entry_->ResetPreedit();
    text_entry_->QueueRefresh(true, true);
}

void IBusIMEContext::OnEnable(IBusInputContext * )
{
    LOG_DEBUG(logger) << "On enable";

    text_entry_->ime_active_ = true;
    text_entry_->text_changed.emit(text_entry_);
    UpdateCursorLocation();
}

void IBusIMEContext::OnDisable(IBusInputContext * )
{
    LOG_DEBUG(logger) << "On disable";
    text_entry_->ime_active_ = false;
    text_entry_->ResetPreedit();
    text_entry_->QueueRefresh(true, true);
}

void IBusIMEContext::OnDestroy(IBusInputContext * )
{
    LOG_DEBUG(logger) << "On Destroy";

    if (!context_)
        return;

    g_cancellable_cancel(cancellable_);
    g_signal_handlers_disconnect_by_data(context_, this);
    g_object_unref(context_);
    context_ = nullptr;
}

void IBusIMEContext::ProcessKeyEventDone(IBusInputContext *context, GAsyncResult *res,
                                         ProcessKeyEventData *data)
{
    LOG_DEBUG(logger) << "Key event processed";
    std::unique_ptr<ProcessKeyEventData> key_ev(data);

    GError *error  = nullptr;
    bool processed = ibus_input_context_process_key_event_async_finish(context, res, &error);

    if (error) {
        if (!g_error_matches(error, G_IO_ERROR, G_IO_ERROR_CANCELLED)) {
            LOG_ERROR(logger) << "Process Key Event failed: " << error->message << ".";
        }

        g_error_free(error);
        return;
    }

    nuxAssert(key_ev->context->context_ == context);

    if (!processed) {
        key_ev->context->text_entry_->ProcessKeyEvent(
            key_ev->event.type(), key_ev->event.key_sym(),
            key_ev->event.flags() | IBUS_IGNORED_MASK, key_ev->event.character().c_str(), 0);
    }
}

std::vector<Event> IBusIMEContext::ParseIBusHotkeys(const gchar **keybindings)
{
    std::vector<Event> hotkeys;

    for (int i = 0; keybindings && keybindings[i]; ++i) {
        gchar **binding = g_strsplit(keybindings[i], "+", -1);

        if (binding) {
            Event ev;
            ev.type = EVENT_KEY_DOWN;

            for (int j = 0; binding && binding[j]; ++j) {
                if (strcmp(binding[j], "Release") == 0) {
                    ev.type = EVENT_KEY_UP;
                    continue;
                }

                KeySym key       = XStringToKeysym(binding[j]);
                bool is_modifier = false;

                if (key) {
                    switch (key) {
                    case XK_Caps_Lock:
                    case XK_Shift_Lock:
                    case XK_Num_Lock:
                    case XK_Scroll_Lock:
                        is_modifier = true;
                    }
                } else {

                    key         = XStringToKeysym((std::string(binding[j]) + "_L").c_str());
                    is_modifier = (key != 0);
                }

                if (is_modifier) {
                    switch (key) {
                    case XK_Control_L:
                    case XK_Control_R:
                        ev.key_modifiers |= KEY_MODIFIER_CTRL;
                        break;
                    case XK_Shift_L:
                    case XK_Shift_R:
                    case XK_Shift_Lock:
                        ev.key_modifiers |= KEY_MODIFIER_SHIFT;
                        break;
                    case XK_Alt_L:
                    case XK_Alt_R:
                        ev.key_modifiers |= KEY_MODIFIER_ALT;
                        break;
                    case XK_Super_L:
                    case XK_Super_R:
                        ev.key_modifiers |= KEY_MODIFIER_SUPER;
                        break;
                    case XK_Caps_Lock:
                        ev.key_modifiers |= KEY_MODIFIER_CAPS_LOCK;
                        break;
                    case XK_Num_Lock:
                        ev.key_modifiers |= KEY_MODIFIER_NUMLOCK;
                        break;
                    case XK_Scroll_Lock:
                        ev.key_modifiers |= KEY_MODIFIER_SCROLLLOCK;
                        break;

                    }
                }
                if (!is_modifier && key)
                    ev.x11_keysym = key;
            }
            if (ev.x11_keysym) {
                hotkeys.push_back(ev);
            }
            g_strfreev(binding);
        }
    }

    return hotkeys;
}

void IBusIMEContext::UpdateHotkeys()
{
    if (IBusConfig *conf = ibus_bus_get_config(bus_)) {
        GVariant *val             = ibus_config_get_value(conf, "general/hotkey", "triggers");
        const gchar **keybindings = g_variant_get_strv(val, nullptr);

        hotkeys_ = ParseIBusHotkeys(keybindings);

        g_variant_unref(val);
        g_free(keybindings);
    }
}

bool IBusIMEContext::IsHotkeyEvent(EventType type, unsigned long keysym,
                                   unsigned long modifiers) const
{
    for (Event const &ev : hotkeys_) {
        if (ev.x11_keysym == keysym && (ev.type == type || type == EVENT_KEY_DOWN)) {
            if (ev.type == EVENT_KEY_UP)
                return (modifiers & ev.key_modifiers);
            else
                return (ev.key_modifiers == modifiers);
        }
    }
    return false;
}
}
