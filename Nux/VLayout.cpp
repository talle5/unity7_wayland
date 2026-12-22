

#include "VLayout.h"

namespace nux
{

static const int VERROR = 0;
(VLayout);

VLayout::VLayout()) : LinearLayout()
{
#if DEBUG_LAYOUT
    m_h_in_margin           = 10;
    left_padding_           = 10;
    right_padding_          = 10;
    space_between_children_ = 10;
    top_padding_            = 10;
    bottom_padding_         = 10;
#endif




    m_ContentStacking = eStackTop;
}

VLayout::VLayout(std::string name) : LinearLayout()
{
    m_name = name;
#if DEBUG_LAYOUT
    m_h_in_margin           = 10;
    left_padding_           = 10;
    right_padding_          = 10;
    space_between_children_ = 10;
    top_padding_            = 10;
    bottom_padding_         = 10;
#endif

    m_ContentStacking = eStackTop;
}

VLayout::~VLayout() {}

void VLayout::GetCompositeList(std::list<Area *> *ViewList)
{
    std::list<Area *>::iterator it;

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
        if ((*it)->IsView()) {
        View *ic = static_cast<\1>(\2);
        ViewList->push_back(ic);
        } else if ((*it)->IsLayout()) {
        Layout *layout = static_cast<\1>(\2);
        layout->GetCompositeList(ViewList);
        }
    }
}



void VLayout::ComputeStacking(int remaining_height, int &offset_space, int &element_margin)
{
    int per_element_space = 0;
    int total_used_space  = 0;
    int n_elements        = 0;

    std::list<Area *>::iterator it;

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {

        if ((*it)->IsVisible()) {
            total_used_space += (*it)->GetBaseHeight();
            n_elements++;
        }
    }

    if (n_elements != 0) {

        per_element_space = (remaining_height - total_used_space) / int(n_elements);
    }

    if (per_element_space < 0) {
        per_element_space = 0;
    }

    int margin;

    if (per_element_space > 0) {
        margin = (per_element_space) / 2;
    } else {
        margin = 0;
    }

    LayoutContentDistribution stacking = GetContentDistribution();

    switch (stacking) {
    case MAJOR_POSITION_START: {
        offset_space   = 0;
        element_margin = 0;
    } break;

    case MAJOR_POSITION_END: {
        offset_space = (remaining_height - total_used_space);

        if (offset_space < 0)
            offset_space = 0;

        element_margin = 0;
    } break;

    case eStackCenter: {
        offset_space = (remaining_height - total_used_space) / 2;

        if (offset_space < 0)
            offset_space = 0;

        element_margin = 0;
    } break;

    case eStackExpand:
    default: {
        offset_space   = 0;
        element_margin = margin;
    } break;
    }
}

long VLayout::ComputeContentSize()
{
    if (_layout_element_list.size() == 0) {
        return eCompliantHeight | eCompliantWidth;
    }

    std::list<Area *>::iterator it;

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
        (*it)->SetLayoutDone(false);
    }

    int original_width = GetBaseWidth();

    if (GetScaleFactor() == 0) {



        if (GetParentObject()
            && GetParentObject()->Type().IsObjectType(HLayout::StaticObjectType)) {


            Area::SetBaseWidth(1);
        } else if (GetParentObject()
                   && GetParentObject()->Type().IsObjectType(VLayout::StaticObjectType)) {


            Area::SetBaseHeight(1);
        } else {


            Area::SetBaseWidth(1);
            Area::SetBaseHeight(1);
        }


    } else {


    }

    bool unadjusted_layout = false;
    size_t num_element     = 0;

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
        if ((*it)->IsVisible())
            num_element++;
    }

    do {

        int width  = GetBaseWidth();
        int height = GetBaseHeight();



        width -= (left_padding_ + right_padding_);
        height
            -= (int)(num_element - 1) * space_between_children_ + (top_padding_ + bottom_padding_);


        VLayoutManagement(width, height);


        int current_x = GetBaseX() + left_padding_;
        int current_y = GetBaseY() + top_padding_;



        int offset_space        = 0;
        int space_after_element = 0;
        ComputeStacking(height, offset_space, space_after_element);
        current_y += offset_space;

        for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
            if (!(*it)->IsVisible())
                continue;

            current_y += space_after_element;

            (*it)->SetBaseX(current_x);
            (*it)->SetBaseY(current_y);

            MinorDimensionSize extend          = (*it)->GetExtend();
            MinorDimensionPosition positioning = (*it)->GetPositioning();
            float percentage                   = (*it)->GetPercentage();


            switch (extend) {
            case MINOR_SIZE_PERCENTAGE: {



                int percentage_width = (width * percentage) / 100.0f;
                (*it)->SetBaseWidth(percentage_width);
                break;
            }

            case MINOR_SIZE_MATCHCONTENT: {



                (*it)->ApplyMinWidth();
                break;
            }

            case eFix: {

                break;
            }

            case MINOR_SIZE_FULL:
            default: {
                (*it)->SetBaseWidth(width);
                break;
            }
            }


            if ((*it)->GetBaseWidth() < width) {
                int widget_width = (*it)->GetBaseWidth();

                switch (positioning) {
                case MINOR_POSITION_START: {

                    (*it)->SetBaseX(current_x);
                    break;
                }
                case MINOR_POSITION_END: {
                    if (widget_width < width)
                        (*it)->SetBaseX(current_x + width - widget_width);
                    else
                        (*it)->SetBaseX(current_x);

                    break;
                }

                case MINOR_POSITION_CENTER:
                default: {
                    if (widget_width < width)
                        (*it)->SetBaseX(current_x + (width - widget_width) / 2);
                    else
                        (*it)->SetBaseX(current_x);
                }
                }
            }

            current_y += (*it)->GetBaseHeight() + space_after_element + space_between_children_;
        }


        m_contentWidth
            = GetBaseWidth() - (left_padding_ + right_padding_);

        if (num_element == 0)
            m_fittingHeight = (int)(top_padding_ + bottom_padding_);
        else
            m_fittingHeight = (int)(num_element - 1) * space_between_children_
                              + (top_padding_ + bottom_padding_);

        int element_width;
        unadjusted_layout = false;









        std::vector<int> FullSizeUnadjusted;

        for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
            if (!(*it)->IsVisible())
                continue;

            int ret = 0;

            if (((*it)->IsLayout() || (*it)->IsView())
                ) {
                Geometry pre_geo  = (*it)->GetGeometry();
                ret               = (*it)->ComputeContentSize();
                Geometry post_geo = (*it)->GetGeometry();

                bool larger_width   = pre_geo.width < post_geo.width;
                bool smaller_width  = pre_geo.width > post_geo.width;
                bool larger_height  = pre_geo.height < post_geo.height;
                bool smaller_height = pre_geo.height > post_geo.height;

                if ((larger_height || smaller_height) && ((*it)->IsLayoutDone() == false)) {












                    {
                        unadjusted_layout = true;
                        (*it)->SetLayoutDone(true);
                    }
                }

                if ((smaller_width == false) && ((*it)->GetExtend() == MINOR_SIZE_FULL)
                    && ((*it)->GetBaseWidth() < (*it)->GetMaximumWidth())) {






                    if (!((*it)->IsLayout() && (*it)->GetScaleFactor() == 0))
                        FullSizeUnadjusted.push_back((*it)->GetBaseWidth());
                }

                if ((smaller_width || larger_width)
                    && ((*it)->GetExtend() == MINOR_SIZE_MATCHCONTENT)) {
                    (*it)->SetMinimumWidth((*it)->GetBaseWidth());
                    unadjusted_layout = true;
                }





            }

            m_fittingHeight += (*it)->GetBaseHeight();

            element_width = (*it)->GetBaseWidth();

            if ((*it)->IsSpaceLayout() == false) {
                if ((GetScaleFactor() != 0) && (ret & eSmallerWidth)) {
                    if (m_contentWidth < element_width) {
                        if (m_contentWidth < GetMaximumWidth()) {


                            m_contentWidth    = element_width;
                            unadjusted_layout = true;
                        }
                    }
                } else {
                    if (m_contentWidth <= element_width) {
                        m_contentWidth = element_width;
                    }





                }
            }
        }




        SetBaseWidth(m_contentWidth + (left_padding_ + right_padding_));




        int temp                               = GetWidth() - (left_padding_ + right_padding_);
        std::vector<int>::iterator IntIterator = FullSizeUnadjusted.begin();

        for (IntIterator = FullSizeUnadjusted.begin(); IntIterator != FullSizeUnadjusted.end();
             ++IntIterator) {
            if ((*IntIterator) < temp) {
                unadjusted_layout = true;
            }
        }
    } while (unadjusted_layout);


    m_fittingWidth = m_contentWidth + (left_padding_ + right_padding_);








    if (GetBaseHeight() < m_fittingHeight) {
        SetBaseHeight(m_fittingHeight);
    }

    m_contentHeight      = m_fittingHeight;
    long size_compliance = 0L;

    ComputeContentPosition(0, 0);

    if (GetBaseWidth() > original_width + VERROR) {
#if DEBUG_LAYOUT_COMPUTATION



        std::cout << "ComputeContentSize: VLayout Width block at " << GetWidth() << std::endl;
#endif
        size_compliance |= eLargerWidth;
    } else if (GetBaseWidth() + VERROR < original_width) {
#if DEBUG_LAYOUT_COMPUTATION

        std::cout << "ComputeContentSize: VLayout Width smaller = " << GetWidth() << std::endl;
#endif
        size_compliance |= eSmallerWidth;
    } else {
#if DEBUG_LAYOUT_COMPUTATION

        std::cout << "ComputeContentSize: VLayout Width compliant = " << GetWidth() << std::endl;
#endif
        size_compliance |= eCompliantWidth;
    }

    {
#if DEBUG_LAYOUT_COMPUTATION

        std::cout << "ComputeContentSize: VLayout Height compliant = " << m_fittingHeight
                  << std::endl;
#endif
        size_compliance |= eCompliantHeight;
    }

    return size_compliance;
}

void VLayout::VLayoutManagement(int , int height)
{
    bool need_recompute = false;

    do {
        int available_height  = height;
        int max_stretchfactor = GetMaxStretchFactor();
        std::list<Area *>::iterator it;

        for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
            if (!(*it)->IsVisible())
                continue;

            if (((*it)->GetScaleFactor() == 0) && ((*it)->IsLayoutDone() != true)) {
                (*it)->ApplyMinHeight();
            }
        }

        if (max_stretchfactor == 0) {


            if (GetScaleFactor() == 0) {

                int h = 0;
                for (it = _layout_element_list.begin();
                     it != _layout_element_list.end() && !need_recompute; ++it) {
                    if (!(*it)->IsVisible())
                        continue;

                    h += (*it)->GetBaseHeight();
                }
                SetBaseHeight(h);
            }
            return;
        }

        for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
            if (!(*it)->IsVisible())
                continue;

            if ((*it)->GetScaleFactor() == 0 || (*it)->IsLayoutDone() == true) {
                available_height -= (*it)->GetBaseHeight();
            }
        }

        if (available_height <= 2) {
            for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
                if (!(*it)->IsVisible())
                    continue;

                if (((*it)->GetScaleFactor() != 0) && (*it)->IsArea()) {



                    (*it)->ApplyMinHeight();
                    (*it)->SetLayoutDone(true);
                } else if (((*it)->GetScaleFactor() != 0) && ((*it)->IsLayout())
                           && ((*it)->IsLayoutDone() == false)) {

                    (*it)->ApplyMinHeight();
                    (*it)->SetLayoutDone(false);
                } else if (((*it)->GetScaleFactor() != 0) && ((*it)->IsLayoutDone() == false)) {
                    (*it)->ApplyMinHeight();




                }
            }

            return;
        }

        float cumul                       = 0;
        Area *LastElementThatCanBeResized = 0;
        int total_distributed_size        = 0;

        for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
            if (!(*it)->IsVisible())
                continue;

            if (((*it)->GetScaleFactor() != 0) && ((*it)->IsLayoutDone() == false)) {
                float sf                     = (float)(*it)->GetScaleFactor();
                cumul                       += sf / max_stretchfactor;
                LastElementThatCanBeResized  = (*it);
            } else {
                total_distributed_size += (*it)->GetBaseWidth();
            }
        }









        int ref_height = available_height / cumul;


        need_recompute = false;
        ;

        for (it = _layout_element_list.begin();
             it != _layout_element_list.end() && !need_recompute; ++it) {
            if (!(*it)->IsVisible())
                continue;

            if (((*it)->GetScaleFactor() != 0) && ((*it)->IsLayoutDone() == false)) {
                int sf = (*it)->GetScaleFactor();
                int new_height;

                if (sf == max_stretchfactor) {
                    new_height = ref_height;
                } else {
                    new_height = ref_height * sf / max_stretchfactor;
                }

                total_distributed_size += new_height;

                if (LastElementThatCanBeResized == (*it)) {






                    if (available_height - total_distributed_size > 0) {
                        new_height             += available_height - total_distributed_size;
                        total_distributed_size  = available_height;
                    }
                }

                int elemt_max_height = (*it)->GetMaximumSize().height;
                int elemt_min_height = (*it)->GetMinimumSize().height;







                if (new_height < elemt_min_height) {

                    (*it)->SetBaseHeight(elemt_min_height);

                    if (((*it)->IsLayout() == false) || (*it)->IsSpaceLayout()) {
                        (*it)->SetLayoutDone(true);
                        need_recompute = true;
                    }
                } else if (new_height > elemt_max_height) {

                    (*it)->SetBaseHeight(elemt_max_height);

                    if (((*it)->IsLayout() == false) || (*it)->IsSpaceLayout()) {
                        (*it)->SetLayoutDone(true);
                        need_recompute = true;
                    }







                } else {
                    (*it)->SetBaseHeight(new_height);
                }
            } else {




                unsigned int w = (*it)->GetBaseWidth();
                unsigned int h = (*it)->GetBaseHeight();
                (*it)->SetBaseWidth(w);
                (*it)->SetBaseHeight(h);
            }
        }
    } while (need_recompute);
}

unsigned int VLayout::GetMaxStretchFactor()
{
    unsigned int value = 0;
    unsigned int sf;
    std::list<Area *>::iterator it;

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
        if (!(*it)->IsVisible())
            continue;



        if ((*it)->IsLayoutDone() == false) {
            sf = (*it)->GetScaleFactor();

            if (sf >= value) {
                value = sf;
            }
        }
    }

    return value;
}

void VLayout::ComputeContentPosition(float offsetX, float offsetY)
{
    std::list<Area *>::iterator it;
    {
        unsigned int num_element = 0;

        for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
            if ((*it)->IsVisible())
                num_element++;
        }

        int width  = GetBaseWidth();
        int height = GetBaseHeight();

        width -= (left_padding_ + right_padding_);
        height
            -= (int)(num_element - 1) * space_between_children_ + (top_padding_ + bottom_padding_);


        int current_x
            = GetBaseX() + left_padding_ + offsetX;
        int current_y
            = GetBaseY() + top_padding_ + offsetY;

        int offset_space   = 0;
        int element_margin = 0;
        ComputeStacking(height, offset_space, element_margin);
        current_y += offset_space;

        for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
            if (!(*it)->IsVisible())
                continue;
            current_y += element_margin;

            (*it)->SetBaseX(current_x);
            (*it)->SetBaseY(current_y);

            MinorDimensionPosition positioning = (*it)->GetPositioning();

            if ((*it)->GetBaseWidth() < width) {
                int widget_width = (*it)->GetBaseWidth();

                switch (positioning) {
                case MINOR_POSITION_START: {

                    (*it)->SetBaseX(current_x);
                    break;
                }
                case MINOR_POSITION_END: {
                    if (widget_width < width)
                        (*it)->SetBaseX(current_x + width - widget_width);
                    else
                        (*it)->SetBaseX(current_x);

                    break;
                }

                case MINOR_POSITION_CENTER:
                default: {
                    if (widget_width < width)
                        (*it)->SetBaseX(current_x + (width - widget_width) / 2);
                    else
                        (*it)->SetBaseX(current_x);
                }
                }
            }

            current_y += (*it)->GetBaseHeight() + element_margin + space_between_children_;
        }
    }

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
        if (!(*it)->IsVisible())
            continue;

        if ((*it)->Type().IsDerivedFromType(Layout::StaticObjectType)) {
            (*it)->ComputeContentPosition(offsetX, offsetY);
        } else if ((*it)->Type().IsDerivedFromType(View::StaticObjectType)) {
            (*it)->ComputeContentPosition(offsetX, offsetY);
        }
    }
}

Area *VLayout::KeyNavIteration(KeyNavDirection direction)
{
    if (_layout_element_list.size() == 0)
        return nullptr;

    if (IsVisible() == false)
        return nullptr;

    if (next_object_to_key_focus_area_) {
        if ((direction == KEY_NAV_LEFT) || (direction == KEY_NAV_RIGHT)) {

            return nullptr;
        }
        std::list<Area *>::iterator it;
        std::list<Area *>::iterator it_next;
        it = std::find(_layout_element_list.begin(), _layout_element_list.end(),
                       next_object_to_key_focus_area_);

        if (it == _layout_element_list.end()) {

            nuxAssert(0);
            return nullptr;
        }

        it_next = it;
        ++it_next;

        if ((direction == KEY_NAV_UP) && (it == _layout_element_list.begin())) {

            return nullptr;
        }

        if ((direction == KEY_NAV_DOWN) && (it_next == _layout_element_list.end())) {

            return nullptr;
        }

        if (direction == KEY_NAV_UP) {
            --it;
            Area *key_nav_focus = (*it)->KeyNavIteration(direction);

            while (key_nav_focus == nullptr) {
                if (it == _layout_element_list.begin())
                    break;

                --it;
                key_nav_focus = (*it)->KeyNavIteration(direction);
            }

            return key_nav_focus;
        }

        if (direction == KEY_NAV_DOWN) {
            ++it;
            Area *key_nav_focus = (*it)->KeyNavIteration(direction);

            while (key_nav_focus == nullptr) {
                ++it;
                if (it == _layout_element_list.end())
                    break;

                key_nav_focus = (*it)->KeyNavIteration(direction);
            }

            return key_nav_focus;
        }
    } else {
        Area *key_nav_focus = nullptr;

        if (direction == KEY_NAV_UP) {
            std::list<Area *>::reverse_iterator it = _layout_element_list.rbegin();
            key_nav_focus                          = (*it)->KeyNavIteration(direction);

            while (key_nav_focus == nullptr) {
                ++it;
                if (it == _layout_element_list.rend())
                    break;

                key_nav_focus = (*it)->KeyNavIteration(direction);
            }
        } else {
            std::list<Area *>::iterator it = _layout_element_list.begin();
            key_nav_focus                  = (*it)->KeyNavIteration(direction);

            while (key_nav_focus == nullptr) {
                ++it;
                if (it == _layout_element_list.end())
                    break;

                key_nav_focus = (*it)->KeyNavIteration(direction);
            }
        }

        return key_nav_focus;
    }

    return nullptr;
}
}
