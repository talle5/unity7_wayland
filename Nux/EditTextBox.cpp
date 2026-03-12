

#include "Events.h"
#include "GraphicsEngine.h"

#include "EditTextBox.h"
#include "KeyboardHandler.h"
#include "NuxCore.h"

#include "Rect.h"
#include "TimerProc.h"
#include "Validator.h"
#include "VirtualKeyCodes.h"
#include <cstddef>
#include <string>

namespace nux
{
EditTextBox::EditTextBox(const char *Caption) : View()
{
    m_Validator          = nullptr;
    BlinkCursor          = false;
    m_ScrollTimerHandler = 0;
    m_BlinkTimerFunctor  = nullptr;
    m_WriteAlpha         = true;
    m_Prefix             = "";
    m_Suffix             = "";

    key_nav_mode_    = false;
    text_input_mode_ = false;

    SetGeometry(Geometry(0, 0, 3 * DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));
    SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);
    SetGeometry(Geometry(0, 0, 3 * DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));
    mouse_down.connect([this](auto const([this](auto const&... args) { EditTextBox::RecvMouseDown(args...); })... args) { EditTextBox::RecvMouseDown(args...); });
    mouse_drag.connect([this](auto const([this](auto const&... args) { EditTextBox::RecvMouseDrag(args...); })... args) { EditTextBox::RecvMouseDrag(args...); });
    mouse_up.connect([this](auto const([this](auto const&... args) { EditTextBox::RecvMouseUp(args...); })... args) { EditTextBox::RecvMouseUp(args...); });
    mouse_double_click.connect([this](auto const([this](auto const&... args) { EditTextBox::RecvMouseDoubleClick(args...); })... args) { EditTextBox::RecvMouseDoubleClick(args...); });

    key_down.connect([this](auto const([this](auto const&... args) { EditTextBox::RecvKeyEvent(args...); })... args) { EditTextBox::RecvKeyEvent(args...); });

    begin_key_focus.connect([this](auto const([this](auto const&... args) { EditTextBox::RecvStartKeyFocus(args...); })... args) { EditTextBox::RecvStartKeyFocus(args...); });
    end_key_focus.connect([this](auto const([this](auto const&... args) { EditTextBox::RecvEndKeyFocus(args...); })... args) { EditTextBox::RecvEndKeyFocus(args...); });

    SetText(Caption);
    SetTextColor(color::White);
    m_BackgroundColor             = RGB(0xFF343434);
    m_SelectedTextColor           = RGB(0xFFFAFAFA);
    m_SelectedTextBackgroundColor = RGB(0xFF777777);
    m_TextBlinkColor              = RGB(0xFF003D0A);
    m_CursorColor                 = RGB(0xFFDDDDDD);

    hlayout = new HLayout();
    SetLayout(hlayout);

    m_BlinkTimerFunctor = new TimerFunctor();
    m_BlinkTimerFunctor->tick.connect(
        [this](auto const([this](auto const&... args) { EditTextBox::BlinkCursorTimerInterrupt(args...); })... args) { EditTextBox::BlinkCursorTimerInterrupt(args...); });

    m_ScrollTimerFunctor = new TimerFunctor();
    m_ScrollTimerFunctor->tick.connect([this](auto const([this](auto const&... args) { EditTextBox::ScrollTimerInterrupt(args...); })... args) { EditTextBox::ScrollTimerInterrupt(args...); });

    SetAcceptKeyboardEvent(true);
    EnableDoubleClick(true);
}

EditTextBox::~EditTextBox()
{
    delete m_BlinkTimerFunctor;
    delete m_ScrollTimerFunctor;
    delete m_Validator;

    if (m_BlinkTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_BlinkTimerHandler);

    m_BlinkTimerHandler = 0;
}

void EditTextBox::ScrollTimerInterrupt(void * )
{
    Geometry base      = GetGeometry();
    const Event &event = nux::GraphicsEngine::GetPtr().GetCurrentEvent();

    int X = event.x;
    m_KeyboardHandler.CaretAutoScroll(event.x, event.y, base);

    if (((X < base.x) && (m_KeyboardHandler.GetCursorPosition() > 0))
        || ((X > base.x + base.GetWidth())
            && (m_KeyboardHandler.GetCursorPosition() < m_KeyboardHandler.GetLength()))) {
        m_ScrollTimerHandler = GetTimer().AddOneShotTimer(50, m_ScrollTimerFunctor, this);
    } else {
        GetTimer().RemoveTimerHandler(m_BlinkTimerHandler);
        m_ScrollTimerHandler = 0;
    }


    StopBlinkCursor(false);
    StartBlinkCursor(false);
}

void EditTextBox::BlinkCursorTimerInterrupt(void * )
{
    GetTimer().RemoveTimerHandler(m_BlinkTimerHandler);
    m_BlinkTimerHandler = GetTimer().AddOneShotTimer(500, m_BlinkTimerFunctor, this);
    BlinkCursor         = !BlinkCursor;
}

void EditTextBox::StopBlinkCursor(bool BlinkState)
{
    GetTimer().RemoveTimerHandler(m_BlinkTimerHandler);
    m_BlinkTimerHandler = 0;
    BlinkCursor         = BlinkState;
}

void EditTextBox::StartBlinkCursor(bool BlinkState)
{
    m_BlinkTimerHandler = GetTimer().AddOneShotTimer(500, m_BlinkTimerFunctor, this);
    BlinkCursor         = BlinkState;
}

void EditTextBox::SetValidator(const Validator *validator)
{
    nuxAssert(validator != nullptr);
    delete m_Validator;
    m_Validator = validator->Clone();
}

void EditTextBox::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();

    {
        graphics_engine.PushClippingRectangle(base);

        GetPainter().Paint2DQuadColor(graphics_engine, base, RGB(m_BackgroundColor));

        if (HasKeyboardFocus()) {

            GetPainter().PaintColorTextLineEdit(
                graphics_engine, GetGeometry(), m_KeyboardHandler.GetTextLine(), GetTextColor(),
                m_WriteAlpha, m_SelectedTextColor, m_SelectedTextBackgroundColor, m_TextBlinkColor,
                m_CursorColor, !BlinkCursor, m_KeyboardHandler.GetCursorPosition(),
                m_KeyboardHandler.GetPositionX(), m_KeyboardHandler.GetTextSelectionStart(),
                m_KeyboardHandler.GetTextSelectionEnd());
        } else {
            GetPainter().PaintTextLineStatic(graphics_engine, GetFont(), GetGeometry(),
                                             m_KeyboardHandler.GetTextLine(), GetTextColor());
        }
    }
    graphics_engine.PopClippingRectangle();
}

void EditTextBox::DrawContent(GraphicsEngine & , bool ) {}

void EditTextBox::SetText(const char *Caption)
{
    std::string s(Caption);
    SetText(s);
}

void EditTextBox::SetText(const std::string &Caption)
{
    std::string s(Caption);
    size_t pos = s.find(m_Prefix, 0);
    if (pos == 0) {
        s.erase(0, m_Prefix.size());
    }
    pos = s.rfind(m_Suffix);
    if (pos != std::string::npos && pos == s.size() - m_Suffix.size()) {
        s.erase(pos);
    }

    if (ValidateKeyboardEntry(s.c_str())) {
        m_Text = (m_Prefix + s) + m_Suffix;
        m_KeyboardHandler.SetText(m_Text);
        m_temporary_caption = m_Text;
        sigSetText.emit(this);
    }
}

const char *EditTextBox::GetText() const { return m_Text.c_str(); }


std::string EditTextBox::GetCleanText() const
{
    std::string CleanText(m_Text);
    size_t pos = CleanText.find(m_Prefix, 0);
    if (pos == 0) {
        CleanText.erase(0, m_Prefix.size());
    }
    pos = CleanText.rfind(m_Suffix);
    if (pos != std::string::npos && pos == CleanText.size() - m_Suffix.size()) {
        CleanText.erase(pos);
    }
    return CleanText;
}

void EditTextBox::RecvMouseDoubleClick(int , int , unsigned long ,
                                       unsigned long )
{ m_KeyboardHandler.SelectAllText(); }

void EditTextBox::RecvMouseUp(int x, int y, unsigned long ,
                              unsigned long )
{
    m_KeyboardHandler.MouseUp(x, y);

    if (m_ScrollTimerHandler.IsValid()) {
        GetTimer().RemoveTimerHandler(m_ScrollTimerHandler);
        m_ScrollTimerHandler = 0;
    }
}

void EditTextBox::RecvMouseDown(int x, int y, unsigned long ,
                                unsigned long )
{
    if (HasKeyboardFocus() == false) {

        m_KeyboardHandler.EnterFocus();
    } else {

        m_KeyboardHandler.UnselectAllText();
        m_KeyboardHandler.MouseDown(x, y);


        StopBlinkCursor(false);
        StartBlinkCursor(false);
    }
}

void EditTextBox::RecvMouseDrag(int x, int y, int , int ,
                                unsigned long , unsigned long )
{
    Geometry base = GetGeometry();

    int X = x + base.x;

    if ((!m_ScrollTimerHandler.IsValid()) && ((X < base.x) || (X > base.x + base.GetWidth()))) {
        m_ScrollTimerHandler = GetTimer().AddOneShotTimer(25, m_ScrollTimerFunctor, this);
    } else if ((X >= base.x) && (X < base.x + base.GetWidth())) {
        m_KeyboardHandler.MouseDrag(x, y);


        StopBlinkCursor(false);
        StartBlinkCursor(false);
    }
}

long EditTextBox::PostLayoutManagement(long LayoutResult)
{
    long ret = View::PostLayoutManagement(LayoutResult);

    m_KeyboardHandler.SetClipRegion(GetGeometry());
    return ret;
}

void EditTextBox::RecvKeyEvent(unsigned long eventType,
                               unsigned long keysym,
                               unsigned long state,
                               const char *character,
                               unsigned short  )
{

    if (eventType == NUX_KEYDOWN)
        text_input_mode_ = true;

    m_KeyboardHandler.ProcessKey(eventType, keysym, state, character[0], GetGeometry());


    StopBlinkCursor(false);

    StartBlinkCursor(false);

    if (character) {
        sigCharacter.emit(this, character[0]);
        sigEditChange.emit(this);
    }

    if (keysym == NUX_VK_ENTER || keysym == NUX_KP_ENTER) {
        std::string str(m_KeyboardHandler.GetTextLine());
        size_t pos = str.rfind(m_Suffix);
        if (pos != std::string::npos && pos == str.size() - m_Suffix.size()) {
            str.erase(pos);
        }

        if (ValidateKeyboardEntry(str.c_str())) {
            m_Text              = m_KeyboardHandler.GetTextLine();
            m_temporary_caption = m_Text;
            sigValidateKeyboardEntry.emit(this, m_Text);
            sigValidateEntry.emit(this);
            m_KeyboardHandler.SelectAllText();
        } else {
            m_Text = m_temporary_caption;
            m_KeyboardHandler.SetText(m_Text);
            m_KeyboardHandler.SelectAllText();
        }
    }

    if (keysym == NUX_VK_ESCAPE) {
        text_input_mode_ = false;
    }
}

bool EditTextBox::ValidateKeyboardEntry(const char *text) const
{
    if (m_Validator) {
        if (m_Validator->Validate(text) == Validator::Acceptable) {
            return true;
        } else {
            return false;
        }
    }

    return true;
}

void EditTextBox::EscapeKeyboardFocus()
{


    m_Text = m_temporary_caption;
    sigEscapeKeyboardFocus.emit(this);
}

void EditTextBox::EnteringKeyboardFocus()
{
    m_KeyboardHandler.SetText(m_Text);
    m_KeyboardHandler.SelectAllText();


    m_temporary_caption = m_Text;
    sigStartKeyboardFocus.emit(this);
}

void EditTextBox::QuitingKeyboardFocus()
{
    std::string CleanText(m_KeyboardHandler.GetTextLine());
    size_t pos = CleanText.find(m_Prefix, 0);
    if (pos == 0) {
        CleanText.erase(0, m_Prefix.size());
    }
    pos = CleanText.rfind(m_Suffix);
    if (pos != std::string::npos && pos == CleanText.size() - m_Suffix.size()) {
        CleanText.erase(pos);
    }

    if (ValidateKeyboardEntry(CleanText.c_str())) {
        CleanText = m_Prefix + CleanText;
        CleanText = CleanText + m_Suffix;

        m_Text = CleanText;
        m_KeyboardHandler.SetText(CleanText);
        m_temporary_caption = m_Text;
        sigValidateKeyboardEntry.emit(this, m_Text);
        sigValidateEntry.emit(this);
    } else {
        m_Text = m_temporary_caption;
        m_KeyboardHandler.SetText(m_Text);
        m_KeyboardHandler.SelectAllText();
    }
}

void EditTextBox::RecvStartKeyFocus()
{
    key_nav_mode_    = true;
    text_input_mode_ = false;

    EnteringKeyboardFocus();
    m_BlinkTimerHandler = GetTimer().AddOneShotTimer(500, m_BlinkTimerFunctor, this);
}

void EditTextBox::RecvEndKeyFocus()
{
    key_nav_mode_    = false;
    text_input_mode_ = false;

    QuitingKeyboardFocus();
    GetTimer().RemoveTimerHandler(m_BlinkTimerHandler);
    m_BlinkTimerHandler = 0;
    BlinkCursor         = false;
}

void EditTextBox::SetDoubleValue(double d) { SetText(std::to_string(static_cast<long double>(d))); }

void EditTextBox::SetIntegerValue(int i) { SetText(std::to_string(static_cast<long long>(i))); }

void EditTextBox::SetTextBackgroundColor(const RGB &color) { m_BackgroundColor = color; }

RGB EditTextBox::GetTextBackgroundColor() const { return m_BackgroundColor; }

bool EditTextBox::IsEmpty()
{
    if (m_Text == "") {
        return true;
    }

    return false;
}

bool EditTextBox::InspectKeyEvent(unsigned int eventType, unsigned int keysym,
                                  const char * )
{
    if ((eventType == NUX_KEYDOWN) && (key_nav_mode_ == true) && (text_input_mode_ == false)) {
        if (keysym == NUX_VK_ENTER || keysym == NUX_KP_ENTER || keysym == NUX_VK_UP
            || keysym == NUX_VK_DOWN || keysym == NUX_VK_LEFT || keysym == NUX_VK_RIGHT
            || keysym == NUX_VK_LEFT_TAB || keysym == NUX_VK_TAB) {
            return false;
        }
    }

    if ((eventType == NUX_KEYDOWN) && (key_nav_mode_ == false) && (text_input_mode_ == false)) {
        return false;
    }

    return true;
}
}
