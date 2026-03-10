

#include "KeyboardHandler.h"
#include "Events.h"
#include "NuxCore.h"
#include "NuxCore/Win32Dialogs/NWin32Clipboard.h"
#include "NuxGraphics/GraphicsEngine.h"
#include "Rect.h"
#include "VirtualKeyCodes.h"
#include <string>

namespace nux
{

int BaseKeyboardHandler::s_jump_offset_at_borders = 60;
int BaseKeyboardHandler::s_cursor_width           = 4;

BaseKeyboardHandler::BaseKeyboardHandler()
{
    m_text_positionx           = 0;
    m_text_positiony           = 0;
    m_previous_cursor_position = 0;
    m_clip_region              = Rect(0, 0, 100, 20);
    m_KeyType                  = eAlphaNumeric;
    m_first_visible_char       = 0;
    m_mouse_drag               = false;
    m_mouse_inside_text_area   = true;
    m_entering_focus           = false;
    m_Font                     = GetSysFont();

    m_caret = m_selection_start = 0;
    m_insert_mode               = true;
}

BaseKeyboardHandler::~BaseKeyboardHandler() = default;

void BaseKeyboardHandler::DeleteSelectionText()
{
    int nFirst = Min(m_caret, m_selection_start);
    int nLast  = Max(m_caret, m_selection_start);

    PlaceCaret(nFirst);
    m_selection_start = m_caret;


    for (int i = nFirst; i < nLast; ++i)
        m_textline.erase(nFirst, 1);
}

void BaseKeyboardHandler::InsertChar(unsigned int ) {}

void BaseKeyboardHandler::ClearText()
{
    m_text_positionx = 0;
    m_text_positiony = 0;
    m_caret          = 0;

    m_previous_cursor_position = 0;
    m_textline.clear();
}

void BaseKeyboardHandler::PlaceCaret(unsigned int nCP)
{
    nuxAssert((static_cast<int>(nCP) >= 0) && (nCP <= (unsigned int)m_textline.length()));
    m_previous_cursor_position = m_caret;
    m_caret                    = nCP;
}

unsigned int BaseKeyboardHandler::NextWordPosition(unsigned int cp)
{
    auto num_char = (unsigned int)m_textline.length();

    if (cp == num_char)
        return cp;

    unsigned int c = cp + 1;

    while (c < num_char - 1) {
        if ((m_textline[c] == char(' ')) && (m_textline[c + 1] != char(' ')))
            return c + 1;

        c++;
    }

    return num_char;
}

unsigned int BaseKeyboardHandler::PrevWordPosition(unsigned int cp)
{
    if (cp == 0)
        return 0;

    unsigned int c = cp - 1;

    while (c > 1) {
        if ((m_textline[c] != char(' ')) && (m_textline[c - 1] == char(' ')))
            return c;

        c--;
    }

    return 0;
}

void BaseKeyboardHandler::MouseDown(int x, int y)
{
    ResolveCaretPosition(x, y);
    m_mouse_drag             = true;
    m_mouse_inside_text_area = true;
    m_entering_focus         = false;
}

void BaseKeyboardHandler::MouseUp(int , int )
{
    m_mouse_drag     = false;
    m_entering_focus = false;
}

void BaseKeyboardHandler::MouseDrag(int x, int y)
{
    if (m_entering_focus)
        return;

    ResolveCaretPosition(x, y);
    m_mouse_inside_text_area = true;
}

void BaseKeyboardHandler::EnterFocus() { m_entering_focus = true; }

void BaseKeyboardHandler::ResolveCaretPosition(int x, int )
{
    if (m_entering_focus)
        return;

    if (m_textline.length() == 0)
        return;

    auto StrLength = (unsigned int)m_textline.length();
    int total              = m_text_positionx;
    unsigned int nCP       = StrLength;

    for (unsigned int i = 0; i < StrLength; i++) {
        unsigned int cw0 = GetFont()->GetCharWidth(m_textline[i]);
        unsigned int cw1 = 0;

        if (i + 1 < StrLength) {
            cw1 = GetFont()->GetCharWidth(m_textline[i + 1]);
        }

        {
            if (total == x) {
                nCP = i;
                break;
            } else if (x < total + static_cast<int>(cw0) / 2) {
                nCP = i;
                break;
            } else if (x < total + static_cast<int>(cw1) / 2) {

                nCP = i + 1;
                break;
            }
        }
        total += cw0;
    }

    PlaceCaret(nCP);

    if (!m_mouse_drag) {
        m_selection_start = m_caret;
    }
}

void BaseKeyboardHandler::CaretAutoScroll(int x, int , Geometry geo)
{
    if (m_entering_focus)
        return;

    if (m_textline.length() == 0)
        return;

    int StrLength = (int)m_textline.length();


    if (x < geo.x) {
        if (m_mouse_inside_text_area) {
            while (
                m_caret
                && (GetFont()->GetCharStringWidth(m_textline.c_str(), m_caret) + m_text_positionx
                    > 0)) {
                --m_caret;

            }

            m_mouse_inside_text_area = false;
        } else if (m_caret) {
            --m_caret;

        } else {
            m_caret = 0;
        }
    } else if (x > geo.x + geo.GetWidth()) {
        if (m_mouse_inside_text_area) {
            while (
                (m_caret != StrLength)
                && (GetFont()->GetCharStringWidth(m_textline.c_str(), m_caret) + m_text_positionx
                    < geo.GetWidth())) {
                ++m_caret;

            }

            m_mouse_inside_text_area = false;
        } else if (m_caret < StrLength) {
            ++m_caret;

        } else {
            m_caret = StrLength;
        }
    }

    AdjustCursorAndTextPosition();
}

long BaseKeyboardHandler::ProcessKey(unsigned long eventType ,
                                     unsigned long keysym ,
                                     unsigned long state ,
                                     char character , const Geometry & )
{


    if (eventType != NUX_KEYDOWN)
        return 0;

    m_need_redraw = true;

    unsigned key = 0;

    if (character != 0)
        key = character;

    long virtual_code = keysym;

    if (key != 0) {
        switch (m_KeyType) {
        case eDecimalNumber: {







            if ((key >= ('0') && key <= ('9')) || (key == ('.')) || (key == ('-'))
                || (key == ('+'))) {
                if (m_caret != m_selection_start) {
                    DeleteSelectionText();
                }


                if ((key == ('-')) || (key == ('+'))) {
                    if ((m_caret == 0) && (m_textline[0] != char('+'))
                        && (m_textline[0] != char('-'))) {



                        if (!m_insert_mode && m_caret < (int)m_textline.length()) {
                            m_textline[m_caret] = key;
                            PlaceCaret(m_caret + 1);
                            m_selection_start = m_caret;
                        } else {

                            if (m_caret <= (int)m_textline.length()) {
                                m_textline.insert(m_caret, 1, key);
                                PlaceCaret(m_caret + 1);
                                m_selection_start = m_caret;
                            }
                        }
                    }
                } else {



                    if (!m_insert_mode && m_caret < (int)m_textline.length()) {
                        m_textline[m_caret] = key;
                        PlaceCaret(m_caret + 1);
                        m_selection_start = m_caret;
                    } else {

                        if (m_caret <= (int)m_textline.length()) {
                            m_textline.insert(m_caret, 1, key);
                            PlaceCaret(m_caret + 1);
                            m_selection_start = m_caret;
                        }
                    }
                }
            }

            break;
        }
        case eIntegerNumber: {

            if ((key >= ('0') && key <= ('9')) || (key == ('-'))
                || (key == ('+'))) {
                if (m_caret != m_selection_start) {
                    DeleteSelectionText();
                }


                if ((key == ('-')) || (key == ('+'))) {



                    if (!m_insert_mode && (m_caret < (int)m_textline.length())) {
                        m_textline[m_caret] = key;
                        PlaceCaret(m_caret + 1);
                        m_selection_start = m_caret;
                    } else {

                        if (m_caret <= (int)m_textline.length()) {
                            m_textline.insert(m_caret, 1, key);
                            PlaceCaret(m_caret + 1);
                            m_selection_start = m_caret;
                        }
                    }
                } else {



                    if (!m_insert_mode && (m_caret < (int)m_textline.length())) {
                        m_textline[m_caret] = key;
                        PlaceCaret(m_caret + 1);
                        m_selection_start = m_caret;
                    } else {

                        if (m_caret <= (int)m_textline.length()) {
                            m_textline.insert(m_caret, 1, key);
                            PlaceCaret(m_caret + 1);
                            m_selection_start = m_caret;
                        }
                    }
                }
            }

            break;
        }

        case eHexadecimalNumber: {
            if ((key >= ('0') && key <= ('9')) || (key >= ('a') && key <= ('f'))
                || (key >= ('A') && key <= ('F')) || (key == ('-'))
                || (key == ('+')))

            {
                if (m_caret != m_selection_start) {
                    DeleteSelectionText();
                }




                if (!m_insert_mode && (m_caret < (int)m_textline.length())) {
                    m_textline[m_caret] = key;
                    PlaceCaret(m_caret + 1);
                    m_selection_start = m_caret;
                } else {

                    if (m_caret <= (int)m_textline.length()) {
                        m_textline.insert(m_caret, 1, key);
                        PlaceCaret(m_caret + 1);
                        m_selection_start = m_caret;
                    }
                }
            }

            break;
        }

        case eBinaryNumber: {

            if ((key >= ('0') && key <= ('1'))) {
                if (m_caret != m_selection_start) {
                    DeleteSelectionText();
                }




                if (!m_insert_mode && (m_caret < (int)m_textline.length())) {
                    m_textline[m_caret] = key;
                    PlaceCaret(m_caret + 1);
                    m_selection_start = m_caret;
                } else {

                    if (m_caret <= (int)m_textline.length()) {
                        m_textline.insert(m_caret, 1, key);
                        PlaceCaret(m_caret + 1);
                        m_selection_start = m_caret;
                    }
                }
            }

            break;
        }

        case eAlphaNumeric:
        default: {
            if (key > 0x1F && key < 0x7f) {
                if (m_caret != m_selection_start) {
                    DeleteSelectionText();
                }




                if (!m_insert_mode && (m_caret < (int)m_textline.length())) {
                    m_textline[m_caret] = key;
                    PlaceCaret(m_caret + 1);
                    m_selection_start = m_caret;
                } else {

                    if (m_caret <= (int)m_textline.length()) {
                        m_textline.insert(m_caret, 1, key);
                        PlaceCaret(m_caret + 1);
                        m_selection_start = m_caret;
                    }
                }
            }

            break;
        }
        }
    }


    if ((virtual_code == NUX_VK_C) && (state & NUX_STATE_CTRL)) {
        std::string s = GetSelectedText();
    }


    if ((virtual_code == NUX_VK_V) && (state & NUX_STATE_CTRL)) {
        std::string s      = "Paste not implemented yet";
        unsigned int start = GetTextSelectionStart();
        unsigned int end   = GetTextSelectionEnd();
        m_textline.replace(start, end - start, s);

        m_caret = start + (unsigned int)s.length();
        UnselectAllText();
    }

    if (virtual_code == NUX_VK_ESCAPE) {

        UnselectAllText();
    }

    if (virtual_code == NUX_VK_ENTER) {
        SelectAllText();
    }

    if (virtual_code == NUX_VK_BACKSPACE) {
        if (m_caret != m_selection_start) {
            DeleteSelectionText();
        } else {

            if (m_caret > 0) {
                m_textline.erase(m_caret - 1, 1);
                PlaceCaret(m_caret - 1);

                m_selection_start = m_caret;
            }
        }
    } else if (virtual_code == NUX_VK_DELETE) {

        if (m_caret != m_selection_start) {
            DeleteSelectionText();
        } else {

            if (m_caret < (int)m_textline.length()) {
                m_textline.erase(m_caret, 1);
            }
        }
    } else if (virtual_code == NUX_VK_LEFT) {
        if (IsTextSelected() && ((state & NUX_STATE_SHIFT) == 0)) {

            if (m_caret)
                --m_caret;

            UnselectAllText();
        } else {
            if (state & NUX_STATE_CTRL) {


                m_caret = PrevWordPosition(m_caret);
                PlaceCaret(m_caret);
            } else if (m_caret > 0)
                PlaceCaret(m_caret - 1);

            if ((state & NUX_STATE_SHIFT) == 0) {


                m_selection_start = m_caret;
            }
        }
    } else if (virtual_code == NUX_VK_RIGHT) {
        if (IsTextSelected() && ((state & NUX_STATE_SHIFT) == 0)) {
            m_caret = Max(m_caret, m_selection_start);
            UnselectAllText();
        } else {
            if (state & NUX_STATE_CTRL) {


                m_caret = NextWordPosition(m_caret);
                PlaceCaret(m_caret);
            } else if (m_caret < (int)m_textline.length())
                PlaceCaret(m_caret + 1);

            if ((state & NUX_STATE_SHIFT) == 0) {


                m_selection_start = m_caret;
            }
        }
    } else if (virtual_code == NUX_VK_HOME) {
        if ((state & NUX_STATE_SHIFT) == 0) {
            PlaceCaret(0);


            m_selection_start = m_caret;
        } else {
            PlaceCaret(0);
        }
    } else if (virtual_code == NUX_VK_END) {
        if ((state & NUX_STATE_SHIFT) == 0) {
            PlaceCaret((unsigned int)m_textline.length());


            m_selection_start = m_caret;
        } else {
            PlaceCaret((unsigned int)m_textline.length());
        }
    } else if (virtual_code == NUX_VK_ESCAPE) {
        return virtual_code;
    } else if (virtual_code == NUX_VK_ENTER) {
        return virtual_code;
    } else {
        m_need_redraw = false;
    }

    if (virtual_code == NUX_VK_HOME) {
        m_text_positionx = 0;
    } else if (virtual_code == NUX_VK_END) {
        unsigned int str_width = GetFont()->GetStringWidth(m_textline.c_str());

        if (str_width + s_cursor_width > (unsigned int)m_clip_region.GetWidth())
            m_text_positionx = m_clip_region.GetWidth() - (str_width + s_cursor_width);
        else
            m_text_positionx = 0;
    } else if (m_textline.length() != 0) {
        AdjustCursorAndTextPosition();
        m_need_redraw = true;
    } else if (m_textline.length() == 0) {
        ClearText();
        m_need_redraw = true;
    }

    return virtual_code;
}

void BaseKeyboardHandler::AdjustCursorAndTextPosition()
{
    int str_width = GetFont()->GetStringWidth(m_textline.c_str());
    std::string temp0;

    if (m_caret > 0)
        temp0 = m_textline.substr(0, m_caret - 1);
    else
        temp0 = "";










    std::string temp1 = m_textline.substr(0, m_caret);
    std::string temp2 = m_textline.substr(0, m_caret + 1);
    int str_width0    = GetFont()->GetStringWidth(temp0);
    int str_width1    = GetFont()->GetStringWidth(temp1);
    int str_width2    = GetFont()->GetStringWidth(temp2);

    if ((m_text_positionx + str_width1 + s_cursor_width) > m_clip_region.GetWidth()) {

        if (m_caret == (int)m_textline.length()) {
            m_text_positionx = -(str_width + (int)s_cursor_width - m_clip_region.GetWidth());
        } else {
            int PreviousCharWidth = str_width1 - str_width0;
            int Offset
                = Min<int>(s_jump_offset_at_borders, str_width + s_cursor_width - str_width1);

            while (Offset > m_clip_region.GetWidth()) {
                Offset /= 2;
            }

            if (Offset < PreviousCharWidth)
                Offset = PreviousCharWidth;

            m_text_positionx -= Offset;

            if (m_text_positionx + str_width + s_cursor_width < (int)m_clip_region.GetWidth()) {
                m_text_positionx = -(str_width + (int)s_cursor_width - m_clip_region.GetWidth());
            }
        }
    } else if ((m_text_positionx + str_width1) <= 0) {

        if (m_caret == 0) {
            m_text_positionx = 0;
        } else {
            int NextCharWidth = str_width2 - str_width1;
            int Offset        = Min<int>(s_jump_offset_at_borders, str_width1);

            while (Offset > m_clip_region.GetWidth()) {
                Offset /= 2;
            }

            if (Offset < NextCharWidth)
                Offset = NextCharWidth;

            if (Offset > str_width1) {
                m_text_positionx = 0;
                return;
            }

            m_text_positionx += Offset;

            if (m_text_positionx > 0) {
                m_text_positionx = 0;
            }
        }
    }
}

void BaseKeyboardHandler::MoveCursorAtStart()
{
    m_previous_cursor_position = m_caret;
    m_caret                    = 0;
}
void BaseKeyboardHandler::MoveCursorAtEnd()
{
    auto StrLength     = (unsigned int)m_textline.length();
    m_previous_cursor_position = m_caret;
    m_caret                    = StrLength;
}

void BaseKeyboardHandler::SetKeyEntryType(BaseKeyboardHandler::eKeyEntryType keytype)
{ m_KeyType = keytype; }

BaseKeyboardHandler::eKeyEntryType BaseKeyboardHandler::GetKeyEntryType() { return m_KeyType; }

void BaseKeyboardHandler::SetText(const char *str)
{
    m_textline = str;


    MoveCursorAtStart();
    m_selection_start = Min<int>(m_selection_start, (int)StringLength(str));
    m_caret           = Min<int>(m_caret, (int)StringLength(str));

    if (m_caret < m_selection_start)
        m_selection_start = Max<int>(m_selection_start, (int)StringLength(str));
    else if (m_caret > m_selection_start)
        m_caret = Max<int>(m_caret, (int)StringLength(str));

    m_text_positionx = 0;
}

void BaseKeyboardHandler::SetText(const std::string &s) { SetText(s.c_str()); }

void BaseKeyboardHandler::SetClipRegion(const Geometry &g) { m_clip_region = g; }

void BaseKeyboardHandler::GetTextSelection(int *start, int *end) const
{
    *start = Min(m_selection_start, m_caret);
    *end   = Max(m_selection_start, m_caret);
}

int BaseKeyboardHandler::GetTextSelectionStart() const { return Min(m_selection_start, m_caret); }

int BaseKeyboardHandler::GetTextSelectionEnd() const { return Max(m_selection_start, m_caret); }

void BaseKeyboardHandler::SelectAllText()
{
    m_selection_start = 0;
    m_caret           = (unsigned int)m_textline.length();
    AdjustCursorAndTextPosition();
}

void BaseKeyboardHandler::UnselectAllText() { m_selection_start = m_caret; }

std::string BaseKeyboardHandler::GetSelectedText() const
{
    if (m_selection_start == m_caret) {
        return std::string("");
    } else {
        std::string s = m_textline.substr(GetTextSelectionStart(),
                                          GetTextSelectionEnd() - GetTextSelectionStart());
        return s;
    }
}

bool BaseKeyboardHandler::IsTextSelected()
{
    if (m_caret != m_selection_start)
        return true;

    return false;
}

void BaseKeyboardHandler::SetFont(std::shared_ptr<FontTexture> Font) { m_Font = Font; }

std::shared_ptr<FontTexture> BaseKeyboardHandler::GetFont() const { return m_Font; }

}
