

#ifndef BUTTON_H
#define BUTTON_H
#include "AbstractButton.h"
#include "GraphicsEngine.h"
#include "Size.h"

#include <string>

namespace nux
{
    class HLayout;
    class VLayout;
    class TextureArea;
    class StaticText;



    enum Position
    {
        NUX_POSITION_LEFT,
        NUX_POSITION_RIGHT,
        NUX_POSITION_TOP,
        NUX_POSITION_BOTTOM
    };



    class Button : public AbstractButton
    {
    public:
        enum LayoutType
        {
            HORIZONTAL,
            VERTICAL,
        };

        enum ItemOrder
        {
            IMAGE_FIRST,
            LABEL_FIRST,
        };

        enum Distribution
        {
            START_OF_LAYOUT,
            END_OF_LAYOUT,
            CENTER_OF_LAYOUT,
            SPREAD_OVER_LAYOUT,
        };

        Button(TextureArea* image);
        Button(const std::string& button_label);
        Button(const std::string& button_label, TextureArea* image);
        Button();
        ~Button() override;


        sigc::signal<void(Button*)> click;



        sigc::signal<void(Button*)> state_change;



        void SetLabel(const std::string& button_label);



        [[nodiscard]] std::string GetLabel() const;



        void SetImage(TextureArea* image);



        TextureArea* GetImage();



        void SetImageMinimumSize(int width, int height);



        void SetImageMaximumSize(int width, int height);



        void SetLayoutPadding(int top, int right, int bottom, int left);



        void SetButtonClipRegion(int top_clip, int right_clip, int bottom_clip,
                                 int left_clip);



        void SetDistribution(Distribution distribution);



        void SetItemOrder(ItemOrder item_order);



        void SetLayoutType(LayoutType layout_type);



        void SetSpaceBetweenItems(int space_between_items);



        void Activate();



        void Deactivate();

        virtual void SetLabelFontSize(int point);

    protected:
        LayoutType layout_type_;
        ItemOrder item_order_;
        Distribution distribution_;


        int space_between_items_;
        bool persistent_active_state_;

        int layout_left_padding_;
        int layout_right_padding_;
        int layout_top_padding_;
        int layout_bottom_padding_;

        int left_clip_;
        int right_clip_;
        int top_clip_;
        int bottom_clip_;

        bool SetLabelProperty(std::string& value, std::string const& str);

        void Initialize(const std::string& str, TextureArea* texture_area);

        void BuildLayout(const std::string& str, TextureArea* texture_area);

        TextureArea* image_;
        Size image_minimum_size_;
        Size image_maximum_size_;

        void Draw(GraphicsEngine& graphics_engine, bool force_draw) override;
        virtual void RecvClick(int x, int y, unsigned long button_flags,
                               unsigned long key_flags);


        long ComputeContentSize() override;
    };


}

#endif
