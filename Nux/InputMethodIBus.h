

#ifndef INPUTMETHODIBUS_H
#define INPUTMETHODIBUS_H

#include "../Nux/TextEntry.h"
#include <ibus.h>

namespace nux {

class IBusIMEContext;
class TextEntry;



class KeyEvent {
public:
  KeyEvent(NuxEventType type, unsigned int key_sym, unsigned int key_code,
           unsigned int event_flags, const char *character)
      : type_(type), key_sym_(key_sym), key_code_(key_code),
        key_modifiers_(event_flags), character_(character ? character : "") {}

  [[nodiscard]] NuxEventType type() const { return type_; }
  [[nodiscard]] unsigned int key_sym() const { return key_sym_; }
  [[nodiscard]] unsigned int key_code() const { return key_code_; }
  [[nodiscard]] unsigned int flags() const { return key_modifiers_; }
  [[nodiscard]] std::string character() const { return character_; }

  [[nodiscard]] bool IsShiftDown() const {
    return (key_modifiers_ & KEY_MODIFIER_SHIFT) != 0;
  }
  [[nodiscard]] bool IsControlDown() const {
    return (key_modifiers_ & KEY_MODIFIER_CTRL) != 0;
  }
  [[nodiscard]] bool IsCapsLockDown() const {
    return (key_modifiers_ & KEY_MODIFIER_CAPS_LOCK) != 0;
  }
  [[nodiscard]] bool IsAltDown() const { return (key_modifiers_ & KEY_MODIFIER_ALT) != 0; }

private:
  EventType type_;
  unsigned int key_sym_;
  unsigned int key_code_;
  unsigned int key_modifiers_;
  std::string character_;

  KeyEvent(const KeyEvent &) = delete;
  void operator=(const KeyEvent &) = delete;
};


class ProcessKeyEventData {
public:
  ProcessKeyEventData(IBusIMEContext *context, const KeyEvent &event)
      : context(context), event(event.type(), event.key_sym(), event.key_code(),
                                event.flags(), event.character().c_str()) {}
  IBusIMEContext *context;
  KeyEvent event;
};


class IBusIMEContext {
public:
  explicit IBusIMEContext(TextEntry *text_entry);
  virtual ~IBusIMEContext();


  virtual void Focus();
  virtual void Blur();
  virtual void Reset();
  virtual bool FilterKeyEvent(const KeyEvent &event);
  virtual void SetSurrounding(const std::wstring &text, int cursor_pos);

  [[nodiscard]] bool IsConnected() const;
  [[nodiscard]] bool IsHotkeyEvent(EventType type, unsigned long keysym,
                     unsigned long modifiers) const;

protected:
  static std::vector<Event> ParseIBusHotkeys(const gchar **keybindings);

private:
  void CreateContext();
  void DestroyContext();

  void UpdateCursorLocation();
  static void UpdateHotkeys();



  static void OnConnected_(IBusBus *bus, void *data) {
    nuxDebugMsg("***IBusIMEContext::OnConnected***");
    static_cast<IBusIMEContext *>(data)->OnConnected(bus);
  }
  void OnConnected(IBusBus *bus);


  static void OnDisconnected_(IBusBus *bus, void *data) {
    static_cast<IBusIMEContext *>(data)->OnDisconnected(bus);
  }
  void OnDisconnected(IBusBus *bus);

  static void OnConfigChanged_(IBusConfig *config, gchar *section, gchar *name,
                               GVariant *value, gpointer data) {
    static_cast<IBusIMEContext *>(data)->OnConfigChanged(config, section, name,
                                                         value);
  }
  void OnConfigChanged(IBusConfig *config, gchar *section, gchar *name,
                       GVariant *value);




  static void OnCommitText_(IBusInputContext *context, IBusText *text,
                            void *data) {
    static_cast<IBusIMEContext *>(data)->OnCommitText(context, text);
  }
  void OnCommitText(IBusInputContext *context, IBusText *text);



  static void OnUpdatePreeditText_(IBusInputContext *context, IBusText *text,
                                   guint cursor_pos, bool visible, void *data) {
    reinterpret_cast<IBusIMEContext *>(data)->OnUpdatePreeditText(
        context, text, cursor_pos, visible);
  }
  void OnUpdatePreeditText(IBusInputContext *context, IBusText *text,
                           guint cursor_pos, bool visible);



  static void OnShowPreeditText_(IBusInputContext *context, void *data) {
    static_cast<IBusIMEContext *>(data)->OnShowPreeditText(context);
  }
  void OnShowPreeditText(IBusInputContext *context);



  static void OnHidePreeditText_(IBusInputContext *context, void *data) {
    static_cast<IBusIMEContext *>(data)->OnHidePreeditText(context);
  }
  void OnHidePreeditText(IBusInputContext *context);


  static void OnEnable_(IBusInputContext *context, void *data) {
    static_cast<IBusIMEContext *>(data)->OnEnable(context);
  }
  void OnEnable(IBusInputContext *context);


  static void OnDisable_(IBusInputContext *context, void *data) {
    static_cast<IBusIMEContext *>(data)->OnDisable(context);
  }
  void OnDisable(IBusInputContext *context);


  static void OnDestroy_(IBusInputContext *context, void *data) {
    static_cast<IBusIMEContext *>(data)->OnDestroy(context);
  }
  void OnDestroy(IBusInputContext *context);

  static void ProcessKeyEventDone(IBusInputContext *context, GAsyncResult *res,
                                  ProcessKeyEventData *data);

  TextEntry *text_entry_;
  IBusInputContext *context_;
  GCancellable *cancellable_;
  bool is_focused_{false};

  static IBusBus *bus_;
  static std::vector<Event> hotkeys_;

  IBusIMEContext(const IBusIMEContext &);
  void operator=(const IBusIMEContext &);
};

}
#endif
