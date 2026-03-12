

#ifndef EDITBOX_H
#define EDITBOX_H

#include "KeyboardHandler.h"
#include "TimerProc.h"

namespace nux
{
class HLayout;
class VLayout;
class Layout;
class BaseKeyboardHandler;
class TextLine;
class Validator;

class EditTextBox : public View
{
    public:
    EditTextBox(const char *Caption);
    ~EditTextBox() override;
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;


    bool InspectKeyEvent(unsigned int eventType, unsigned int keysym,
                                 const char *character) override;

    void SetText(const char *Caption);
    void SetText(const std::string &Caption);
    [[nodiscard]] const char *GetText() const;
    [[nodiscard]] unsigned int GetTextSize() const {
        return static_cast<unsigned int>(m_Text.length()); }

    void SetDoubleValue(double d);
    void SetIntegerValue(int i);


    [[nodiscard]] virtual std::string GetCleanText() const;

    void SetTextBackgroundColor(const RGB &color);
    [[nodiscard]] RGB GetTextBackgroundColor() const;

    void SetSelectedTextColor(RGB color) {
        m_SelectedTextColor = color; }
    void SetSelectedTextBackgroundColor(RGB color) {
        m_SelectedTextBackgroundColor = color; }
    void SetTextBlinkColor(RGB color) {
        m_TextBlinkColor = color; }
    void SetCursorColor(RGB color) {
        m_CursorColor = color; }

    [[nodiscard]] RGB GetSelectedTextColor() const {
        return m_SelectedTextColor; }
    [[nodiscard]] RGB GetSelectedTextBackgroundColor() const {
        return m_SelectedTextBackgroundColor; }
    [[nodiscard]] RGB GetTextBlinkColor() const {
        return m_TextBlinkColor; }
    [[nodiscard]] RGB GetCursorColor() const {
        return m_CursorColor; }

    void SetKeyEntryType(BaseKeyboardHandler::eKeyEntryType keytype)
    {
        m_KeyboardHandler.SetKeyEntryType(keytype); }
    BaseKeyboardHandler::eKeyEntryType GetKeyEntryType()
    {
        return m_KeyboardHandler.GetKeyEntryType(); }


    void RecvMouseDoubleClick(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);
    void RecvKeyEvent(unsigned long eventType,
                      unsigned long keysym,
                      unsigned long state,
                      const char *character,
                      unsigned short keyCount );

    void RecvStartKeyFocus();
    void RecvEndKeyFocus();

    void SetPrefix(const char *p) {
        m_Prefix = p; };
    void SetPrefix(const char &p) {
        m_Prefix = p; };
    void SetPrefix(const std::string &p) {
        m_Prefix = p; };
    [[nodiscard]] std::string GetPrefix() const {
        return m_Prefix; };

    void SetSuffix(const char *s) {
        m_Suffix = s; };
    void SetSuffix(const char &s) {
        m_Suffix = s; };
    void SetSuffix(const std::string &s) {
        m_Suffix = s; };
    [[nodiscard]] std::string Getsuffix() const {
        return m_Suffix; };

    void SetValidator(const Validator *validator);

    sigc::signal<void(EditTextBox *(unsigned int))>
        sigCharacter;
    sigc::signal<void(EditTextBox *)> sigEditChange;

    sigc::signal<void(EditTextBox *(const std::string &))> sigValidateKeyboardEntry;
    sigc::signal<void(EditTextBox *)> sigValidateEntry;
    sigc::signal<void(EditTextBox *)> sigSetText;
    sigc::signal<void(EditTextBox *)> sigEscapeKeyboardFocus;
    sigc::signal<void(EditTextBox *)> sigStartKeyboardFocus;
    sigc::signal<void(EditTextBox *)> sigEndKeyboardFocus;

    bool IsTextSelected() {
        return m_KeyboardHandler.IsTextSelected(); }
    bool IsEmpty();

    private:
    bool ValidateKeyboardEntry(const char *text) const;
    void EscapeKeyboardFocus();
    void EnteringKeyboardFocus();
    void QuitingKeyboardFocus();

    long PostLayoutManagement(long LayoutResult) override;

    std::string m_Text;
    HLayout *hlayout;

    RGB m_BackgroundColor;
    RGB m_SelectedTextColor;
    RGB m_SelectedTextBackgroundColor;
    RGB m_TextBlinkColor;
    RGB m_CursorColor;

    BaseKeyboardHandler m_KeyboardHandler;
    std::string m_temporary_caption;
    BaseKeyboardHandler::eKeyEntryType m_keytype;

    Validator *m_Validator;
    std::string m_Suffix;
    std::string m_Prefix;

    bool BlinkCursor;
    void BlinkCursorTimerInterrupt(void *v);
    void StopBlinkCursor(bool BlinkState = false);
    void StartBlinkCursor(bool BlinkState = false);
    TimerFunctor *m_BlinkTimerFunctor;
    TimerHandle m_BlinkTimerHandler;

    void ScrollTimerInterrupt(void *v);
    TimerFunctor *m_ScrollTimerFunctor;
    TimerHandle m_ScrollTimerHandler;



    bool m_WriteAlpha;

    bool text_input_mode_;
    bool key_nav_mode_;

    friend class RGBValuator;
};

}

#endif
