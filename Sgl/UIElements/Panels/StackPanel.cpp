#include "StackPanel.h"

namespace Sgl::UIElements
{
    StackPanel::StackPanel()
    {
        SetName("StackPanel");
    }

    void StackPanel::SetSpacing(float value)
    {
        SetProperty(SpacingProperty, _spacing, value, _spacingSource);
    }

    void StackPanel::SetOrientation(Orientation value)
    {
        SetProperty(OrientationProperty, _orientation, value, _orientationSource);
    }

    void StackPanel::OnPropertyChanged(PropertyBase& property)
    {
        Panel::OnPropertyChanged(property);

        if(property == SpacingProperty || property == OrientationProperty)
        {
            InvalidateMeasure();
        }
    }

    FSize StackPanel::MeasureContent(FSize availableSize)
    {
        FSize size = {};
        auto& children = GetChildren();

        if(children.IsEmpty())
        {
            return size;
        }

        size_t visibleChildren = children.Count();

        if(_orientation == Orientation::Vertical)
        {
            for(auto& child : children)
            {
                if(!child->IsVisible())
                {
                    visibleChildren--;
                }

                child->Measure(availableSize);
                auto [width, height] = child->GetDesiredSize();

                size.Width = std::max(size.Width, width);
                size.Height += height;
            }

            if(visibleChildren > 1)
            {
                size.Height += _spacing * (visibleChildren - 1);	
            }
        }
        else
        {
            for(auto& child : children)
            {
                if(!child->IsVisible())
                {
                    visibleChildren--;
                }

                child->Measure(availableSize);
                auto [width, height] = child->GetDesiredSize();

                size.Width += width;
                size.Height = std::max(size.Height, height);
            }

            if(visibleChildren > 1)
            {
                size.Width += _spacing * (visibleChildren - 1);
            }
        }

        return size;
    }

    void StackPanel::ArrangeContent(FRect rect)
    {
        float spacing = _spacing;
        auto& children = GetChildren();

        if(_orientation == Orientation::Vertical)
        {
            float totalHeight = 0;

            for(auto& child : children)
            {
                auto [_, height] = child->GetDesiredSize();
                spacing = child->IsVisible() ? _spacing : 0.f;

                FRect childRect = rect;
                childRect.y += totalHeight;
                childRect.h = height;

                child->Arrange(childRect);

                totalHeight += height + spacing;
            }
        }
        else
        {
            float totalWidth = 0;

            for(auto& child : children)
            {
                auto [width, _] = child->GetDesiredSize();
                spacing = child->IsVisible() ? _spacing : 0.f;

                FRect childRect = rect;
                childRect.x += totalWidth;
                childRect.w = width;

                child->Arrange(childRect);

                totalWidth += width + spacing;
            }
        }		
    }
}
