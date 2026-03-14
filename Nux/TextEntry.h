#ifndef ENTRY_H
#define ENTRY_H

#include "cairo/cairo.h"
#include "pango/pango.h"
#include "pango/pangocairo.h"

namespace nux
{
class CairoGraphics;
class IBusIMEContext;

class CairoFont
{
    public:
    enum Style { STYLE_NORMAL, STYLE_ITALIC };

    enum Weight { WEIGHT_NORMAL, WEIGHT_BOLD };

    CairoFont(const std::string &family,

              double size, Style style, Weight weight);

    virtual ~CairoFont();

    [[nodiscard]] virtual Style GetStyle() const { return style_; }
    [[nodiscard]] virtual Weight GetWeight() const { return weight_; }
    [[nodiscard]] virtual double GetPointSize() const { return size_; }

    virtual void Destroy() { delete this; }

    [[nodiscard]] const PangoFontDescription *GetFontDescription() const { return font_; }

    private:
    PangoFontDescription *font_;
    double size_;
    Style style_;
    Weight weight_;
};

class TextEntry : public View
{

    public:
    TextEntry(const char *text;
    ~TextEntry() override;

    Area *FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type) override;
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    void PreLayoutManagement() override;
    long PostLayoutManagement(long layoutResult) override;



    void RecvMouseDoubleClick(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);
    void RecvMouseEnter(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseLeave(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvKeyEvent(unsigned long eventType,
                      unsigned long keysym,
                      unsigned long state,
                      const char *character,
                      unsigned short keyCount );

    void RecvStartKeyFocus();
    void RecvEndKeyFocus();

    bool _size_match_text{true};
    IOpenGLBaseTexture *_texture2D;

    void MainDraw();
    void ProcessMouseEvent(int event_type, int x, int y, int dx, int dy,
                           unsigned long button_flags, unsigned long key_flags);
    void ProcessKeyEvent(unsigned long eventType,
                         unsigned long keysym,
                         unsigned long state,
                         const char *character,
                         unsigned short keyCount );

    void FocusInx();
    void FocusOutx();



    nux::SimpleSignal<void(TextEntry *)> text_changed;
    nux::SimpleSignal<void()> activated;
    nux::SimpleSignal<void(int)> cursor_moved;

    void SetText(const char *text);
    [[nodiscard]] std::string const &GetText() const;
    [[nodiscard]] std::string GetTextSelection() const;

    void SetCompletion(const char *text);
    [[nodiscard]] std::string const &GetCompletion() const;

    void SetCompletionColor(const RGB &color);
    [[nodiscard]] RGB const &GetCompletionColor() const;

    void SetTextColor(const RGB &color);
    [[nodiscard]] RGB GetTextColor() const override;
    void SetFontFamily(const char *font);
    void SetFontSize(double font_size);
    void SetFontOptions(const cairo_font_options_t *options);


    void Select(int start, int end);

    void SelectAll();

    [[nodiscard]] CairoGraphics::Alignment GetAlign() const;
    void SetAlign(CairoGraphics::Alignment align);

    bool im_active();
    bool im_running();

    void MoveCursorToLineStart();
    void MoveCursorToLineEnd();

    void SetToggleCursorVisibilityOnKeyFocus(bool b);
    [[nodiscard]] bool GetToggleCursorVisibilityOnKeyFocus() const;


    void SetLoseKeyFocusOnKeyNavDirectionUp(bool b);

    [[nodiscard]] bool GetLoseKeyFocusOnKeyNavDirectionUp() const;


    void SetLoseKeyFocusOnKeyNavDirectionDown(bool b);

    [[nodiscard]] bool GetLoseKeyFocusOnKeyNavDirectionDown() const;


    [[nodiscard]] bool IsInTextInputMode() const;


    void EnterText(const char *str);


    void DeleteText(int start, int end);

    void SetPasswordMode(bool visible);
    void SetVisibility(bool visible);
    void SetPasswordChar(const char *c);
    [[nodiscard]] bool PasswordMode() const;
    std::string GetPasswordChar();

    void PreeditStarted();
    void UpdatePreedit(std::string const &preedit, int cursor);
    void UpdatePreeditAttribs(PangoAttrList *list);
    void ClearPreedit();

    protected:
    bool _block_focus;

    void GeometryChanged(bool position_has_changed, bool size_has_changed) override;


    enum MovementStep { VISUALLY, WORDS, DISPLAY_LINES, DISPLAY_LINE_ENDS, PAGES, BUFFER };


    enum SearchState { NO_MATCH, PARTIAL, MATCH };


    [[nodiscard]] bool IsInitialCompositionKeySym(unsigned long keysym) const;
    [[nodiscard]] bool IsInCompositionMode() const;
    bool HandleComposition(unsigned long keysym);
    SearchState GetCompositionForList(std::vector<unsigned long> const &input,
                                      std::string &composition);

    void QueueTextDraw();

    void ResetLayout();

    PangoLayout *EnsureLayout();

    PangoLayout *CreateLayout();

    CairoGraphics *EnsureCanvas();

    void AdjustScroll();

    void QueueRefresh(bool relayout, bool adjust_scroll);

    void ResetImContext();

    void ResetPreedit();

    void QueueCursorBlink();
    static bool CursorBlinkCallback(TextEntry *data);

    void ShowCursor();
    void HideCursor();


    void DrawCursor(CairoGraphics *canvas);

    virtual void DrawText(CairoGraphics *canvas);

    void GetCursorRects(Rect *strong, Rect *weak);

    void UpdateCursorRegion();

    void UpdateSelectionRegion();


    void MoveCursor(MovementStep step, int count, bool extend_selection);

    int MoveVisually(int current_pos, int count);

    int MoveWords(int current_pos, int count);

    int MoveDisplayLines(int current_pos, int count);

    int MovePages(int current_pos, int count);

    int MoveLineEnds(int current_pos, int count);


    void SetCursor(int cursor);

    int XYToTextIndex(int x, int y);

    bool GetSelectionBounds(int *start, int *end) const;

    void SetSelectionBounds(int selection_bound, int cursor);


    int TextIndexToLayoutIndex(int text_index, bool consider_preedit_cursor);


    int LayoutIndexToTextIndex(int layout_index);


    int GetCharLength(int index);


    int GetPrevCharLength(int index);


    void SelectWord();

    void SelectLine();

    void DeleteSelection();


    virtual void CutClipboard();

    virtual void CopyClipboard();

    virtual void PasteClipboard();

    virtual void PastePrimaryClipboard();

    void BackSpace(MovementStep step);

    void Delete(MovementStep step);

    void ToggleOverwrite();


    RGB GetSelectionBackgroundColor();

    RGB GetSelectionTextColor();


    void GetCursorLocationInLayout(int *strong_x, int *strong_y, int *strong_height, int *weak_x,
                                   int *weak_y, int *weak_height);


    CairoGraphics *canvas_{nullptr};


    PangoLayout *cached_layout_;


    std::string text_;

    std::string preedit_;

    PangoAttrList *preedit_attrs_;


    std::string password_char_;


    std::string completion_;


    RGB completion_color_;


    unsigned long long last_dblclick_time_{0};


    int cursor_{0};

    int preedit_cursor_{0};

    int selection_bound_{0};


    int scroll_offset_x_{0};

    int scroll_offset_y_{0};

    int cursor_blink_timer_{0};

    int cursor_blink_status_{0};


    bool visible_{true};

    bool focused_{false};

    bool need_im_reset_{false};

    bool overwrite_{false};

    bool select_words_{false};

    bool select_lines_{false};

    bool button_{false};

    bool bold_{false};

    bool underline_{false};

    bool strikeout_{false};

    bool italic_{false};

    bool multiline_{false};

    bool wrap_{false};

    bool cursor_visible_{false};

    bool readonly_{false};

    bool content_modified_{false};


    bool selection_changed_{false};


    bool cursor_moved_{false};


    bool update_canvas_{true};


    std::string font_family_;

    double font_size_{12};

    cairo_font_options_t *font_options_;
    double font_dpi_{96.0};


    RGB _text_color;

    CairoGraphics::Alignment align_;

    std::list<Rect> last_selection_region_;
    std::list<Rect> selection_region_;
    std::list<Rect> last_cursor_region_;
    std::list<Rect> cursor_region_;

    bool ime_active_{false};

    bool text_input_mode_{false};

    bool key_nav_mode_{false};

    bool lose_key_focus_on_key_nav_direction_up_{true};
    bool lose_key_focus_on_key_nav_direction_down_{true};
    bool cursor_visible_on_key_focus_only_{false};

    std::vector<unsigned long> composition_list_;

    virtual bool InspectKeyEvent(Event const &event);
    bool InspectKeyEvent(unsigned int eventType, unsigned int keysym,
                                 const char *character) override;
};
}

#endif
