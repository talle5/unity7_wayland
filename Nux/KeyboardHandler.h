

#ifndef KEYBOARDHANDLER_H
#define KEYBOARDHANDLER_H

#include "NuxCore/color/Color.h"
#include "NuxGraphics/Events.h"
#include "NuxGraphics/FontTexture.h"
#include "Utils.h"
#include <string>

namespace nux
{

class GraphicsEngine;

class BaseKeyboardHandler
{
    public:
    enum eKeyEntryType {
        eAlphaNumeric,
        eDecimalNumber,
        eIntegerNumber,
        eHexadecimalNumber,
        eBinaryNumber
    };

    BaseKeyboardHandler();
    virtual ~BaseKeyboardHandler();

    virtual long ProcessKey(unsigned long eventType ,
                            unsigned long keysym ,
                            unsigned long state , char character ,
                            const Geometry &g);

    [[nodiscard]] std::string GetTextLine() const { return m_textline; }
    [[nodiscard]] unsigned int GetLength() const { return static_cast<unsigned int>(m_textline.length()); }

    [[nodiscard]] unsigned int GetCursorPosition() const { return m_caret; }
    [[nodiscard]] bool QueueDraw() const { return m_need_redraw; }
    [[nodiscard]] int GetPositionX() const { return m_text_positionx; }
    [[nodiscard]] int GetPositionY() const { return m_text_positiony; }

    void SetText(const char *str);
    void SetText(const std::string &s);

    void ClearText();
    void PlaceCaret(unsigned int cp);

    void MoveCursorAtStart();
    void MoveCursorAtEnd();

    void SetKeyEntryType(eKeyEntryType keytype);
    eKeyEntryType GetKeyEntryType();

    void SetClipRegion(const Geometry &g);
    void GetTextSelection(int *start, int *end) const;
    [[nodiscard]] int GetTextSelectionStart() const;
    [[nodiscard]] int GetTextSelectionEnd() const;
    [[nodiscard]] std::string GetSelectedText() const;
    void SelectAllText();
    void UnselectAllText();
    bool IsTextSelected();

    void SetPrefix(std::string);
    void SetPostfix(std::string);

    void EnterFocus();

    unsigned int NextWordPosition(unsigned int cp);
    unsigned int PrevWordPosition(unsigned int cp);
    void ResolveCaretPosition(int x, int y);
    void CaretAutoScroll(int x, int y, Geometry geo);
    void MouseDown(int x, int y);
    void MouseUp(int x, int y);
    void MouseDrag(int x, int y);


    void SetFont(std::shared_ptr<FontTexture> Font);
    [[nodiscard]] std::shared_ptr<FontTexture> GetFont() const;

    protected:
    std::shared_ptr<FontTexture> m_Font;
    std::string m_textline;
    int m_previous_cursor_position;
    bool m_need_redraw;
    int m_text_positionx;
    int m_text_positiony;
    Geometry m_clip_region;

    eKeyEntryType m_KeyType;

    int m_caret;
    bool m_insert_mode;

    int m_selection_start;

    int m_first_visible_char;

    void DeleteSelectionText();
    void InsertChar(unsigned int character);
    void AdjustCursorAndTextPosition();

    bool m_entering_focus;
    bool m_mouse_drag;


    bool m_mouse_inside_text_area;


    static int s_jump_offset_at_borders;
    static int s_cursor_width;
};

}

#endif
