#include "Panel.h"

namespace Sgl
{  
    Panel::Panel()
    {
        SetName("Panel");
    }

    UIElementsCollection& Panel::GetChildren()
    {
        return UIElement::GetChildren();
    }

    const UIElementsCollection& Panel::GetChildren() const
    {
        return UIElement::GetChildren();
    }

    FSize Panel::MeasureContent(FSize availableSize)
    {
        FSize size {};

        for(auto& child : GetChildren())
        {
            child->Measure(availableSize);

            auto [width, height] = child->GetDesiredSize();
            
            if(width > size.Width)
            {
                size.Width = width;
            }

            if(height > size.Height)
            {
                size.Height = height;
            }
        }

        return size;
    }

    void Panel::ArrangeContent(FRect rect)
    {
        for(auto& child : GetChildren())
        {
            child->Arrange(rect);
        }
    }
}