#include "DockPanel.h"

namespace Sgl::UIElements
{
    DockPanel::DockPanel()
    {
        SetName("DockPanel");
    }

    void DockPanel::SetDock(const Ref<UIElement>& element, Dock value)
    {
        auto& dock = element->GetLayoutContext<Dock>();

        if(dock == value)
        {
            return;
        }

        dock = value;
        element->InvalidateMeasure();
    }

    Dock DockPanel::GetDock(const Ref<UIElement>& element)
    {
        return element->GetLayoutContext<Dock>();
    }

    void DockPanel::SetLastChildFill(bool value)
    {
        SetProperty(LastChildFillProperty, _lastChildFill, value, _lastChildFillSource);
    }

    void DockPanel::OnPropertyChanged(PropertyBase& property)
    {
        Panel::OnPropertyChanged(property);

        if(property == LastChildFillProperty)
        {
            InvalidateMeasure();
        }
    }

    FSize DockPanel::MeasureContent(FSize availableSize)
    {
        auto& children = GetChildren();

        if(children.Count() == 0)
        {
            return {};
        }

        FSize remainingSize = availableSize;
        auto childrenCount = _lastChildFill ? children.Count() - 1 : children.Count();

        for(size_t i = 0; i < childrenCount; i++)
        {
            auto& child = children[i];

            if(!child->IsVisible())
            {
                continue;
            }

            child->Measure(remainingSize);
            auto [width, height] = child->GetDesiredSize();

            switch(GetDock(child))
            {
                case Dock::Left:
                case Dock::Right:
                {
                    remainingSize.Width -= width;
                    break;
                }

                case Dock::Top:
                case Dock::Bottom:
                {
                    remainingSize.Height -= height;
                    break;
                }
            }
        }

        FSize desiredSize = availableSize - remainingSize;

        if(_lastChildFill)
        {
            auto& lastChild = children.Back();

            if(lastChild->IsVisible())
            {
                lastChild->Measure(remainingSize);
                auto [width, height] = lastChild->GetDesiredSize();
                desiredSize.Width = std::max(desiredSize.Width, width);
                desiredSize.Height = std::max(desiredSize.Height, height);
            }
        }

        return desiredSize;
    }

    void DockPanel::ArrangeContent(FRect rect)
    {
        auto& children = GetChildren();

        if(children.Count() == 0)
        {
            return;
        }
        
        auto remainingRect = rect;
        auto childrenCount = _lastChildFill ? children.Count() - 1 : children.Count();

        for(size_t i = 0; i < childrenCount; i++)
        {
            auto& child = children[i];
            
            if(!child->IsVisible())
            {
                continue;
            }

            float width = 0, height = 0;
            switch(GetDock(child))
            {
                case Dock::Left:
                {
                    width = std::min(child->GetDesiredSize().Width, remainingRect.w);
                    child->Arrange({
                        .x = remainingRect.x,
                        .y = remainingRect.y,
                        .w = width,
                        .h = remainingRect.h
                    });

                    remainingRect.x += width;
                    remainingRect.w -= width;

                    break;
                }

                case Dock::Right:
                {
                    width = std::min(child->GetDesiredSize().Width, remainingRect.w);
                    child->Arrange({
                        .x = remainingRect.x + remainingRect.w - width,
                        .y = remainingRect.y,
                        .w = width,
                        .h = remainingRect.h
                    });

                    remainingRect.w -= width;

                    break;
                }

                case Dock::Top:
                {
                    height = std::min(child->GetDesiredSize().Height, remainingRect.h);
                    child->Arrange({
                        .x = remainingRect.x,
                        .y = remainingRect.y,
                        .w = remainingRect.w,
                        .h = height
                    });

                    remainingRect.y += height;
                    remainingRect.h -= height;

                    break;
                }

                case Dock::Bottom:
                {
                    height = std::min(child->GetDesiredSize().Height, remainingRect.h);
                    child->Arrange({
                        .x = remainingRect.x,
                        .y = remainingRect.y + remainingRect.h - height,
                        .w = remainingRect.w,
                        .h = height
                    });

                    remainingRect.h -= height;

                    break;
                }
            }
        }

        if(_lastChildFill)
        {
            auto& lastChild = children.Back();

            lastChild->Arrange({
                .x = remainingRect.x,
                .y = remainingRect.y,
                .w = remainingRect.w,
                .h = remainingRect.h
            });
        }
    }
}