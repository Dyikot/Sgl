#include "ScrollableView.h"

#include "../Base/Logging.h"

#include "ContentUIElement.h"
#include "RangeBase/ScrollBar.h"

namespace Sgl::UIElements
{
    namespace
    {
        class ScrollContentPresenter : public ContentUIElement
        {
        public:
            ScrollContentPresenter(ScrollInfo& scrollInfo):
                _scrollInfo(scrollInfo)
            {
                SetName("ScrollContentPresenter");
                SetClipToBounds(true);
            }

        protected:
            void ArrangeContent(FRect rect) override
            {
                rect.x -= _scrollInfo.HorizontalOffset;
                rect.y -= _scrollInfo.VerticalOffset;
                rect.w = std::max(rect.w, _scrollInfo.Extent.Width);
                rect.h = std::max(rect.h, _scrollInfo.Extent.Height);
                ContentUIElement::ArrangeContent(rect);
            }
        private:
            ScrollInfo& _scrollInfo;
        };
    }

    ScrollableView::ScrollableView()
    {
        SetName("ScrollableView");
        SetIsFocusable(true);
        BuildTemplate();
    }

    void ScrollableView::SetContent(const Ref<ObservableObject>& value)
    {
        _content->SetContent(value);
    }

    const Ref<ObservableObject>& ScrollableView::GetContent() const
    {
        return _content->GetContent();
    }

    void ScrollableView::SetContentTemplate(const Ref<IDataTemplate>& value)
    {
        _content->SetContentTemplate(value);
    }

    const Ref<IDataTemplate>& ScrollableView::GetContentTemplate() const
    {
        return _content->GetContentTemplate();
    }

    void ScrollableView::SetScrollStep(float value)
    {
        value = std::max(1.0f, value);
        SetProperty(ScrollStepProperty, _scrollStep, value);
    }

    float ScrollableView::GetScrollStep() const
    {
        return _scrollStep;
    }

    void ScrollableView::SetHorizontalOffset(float value)
    {
        value = std::clamp(value, 0.0f, _scrollInfo.MaxHorizontalOffset);

        if(SetProperty(HorizontalOffsetProperty, _scrollInfo.HorizontalOffset, value))
        {
            InvalidateArrange();
            _horizontalScrollBar->SetValue(value);
        }
    }

    float ScrollableView::GetHorizontalOffset() const
    {
        return _scrollInfo.HorizontalOffset;
    }

    void ScrollableView::SetVerticalOffset(float value)
    {
        value = std::clamp(value, 0.0f, _scrollInfo.MaxVerticalOffset);

        if(SetProperty(VerticalOffsetProperty, _scrollInfo.VerticalOffset, value))
        {
            InvalidateArrange();
            _verticalScrollBar->SetValue(value);
        }
    }

    float ScrollableView::GetVerticalOffset() const
    {
        return _scrollInfo.VerticalOffset;
    }

    float ScrollableView::GetMaxHorizontalOffset() const
    {
        return _scrollInfo.MaxHorizontalOffset;
    }

    float ScrollableView::GetMaxVerticalOffset() const
    {
        return _scrollInfo.MaxVerticalOffset;
    }

    FSize ScrollableView::GetExtent() const
    {
        return _scrollInfo.Extent;
    }

    FSize ScrollableView::GetViewport() const
    {
        return _scrollInfo.Viewport;
    }

    void ScrollableView::LineUp() 
    {
        SetVerticalOffset(_scrollInfo.VerticalOffset - _scrollStep);
    }

    void ScrollableView::LineDown()
    {
        SetVerticalOffset(_scrollInfo.VerticalOffset + _scrollStep);
    }

    void ScrollableView::LineLeft()
    {
        SetHorizontalOffset(_scrollInfo.HorizontalOffset - _scrollStep);
    }

    void ScrollableView::LineRight()
    {
        SetHorizontalOffset(_scrollInfo.HorizontalOffset + _scrollStep);
    }

    void ScrollableView::ScrollToTop()
    {
        SetVerticalOffset(0);
    }

    void ScrollableView::ScrollToBottom()
    {
        SetVerticalOffset(_scrollInfo.MaxVerticalOffset);
    }

    void ScrollableView::ScrollToLeft()
    {
        SetHorizontalOffset(0);
    }

    void ScrollableView::ScrollToRight()
    {
        SetHorizontalOffset(_scrollInfo.MaxHorizontalOffset);
    }

    void ScrollableView::OnKeyDown(KeyEventArgs& e)
    {
        UIElement::OnKeyDown(e);

        switch(e.Key)
        {
            case KeyCodes::Home:  
                ScrollToTop(); 
                break;

            case KeyCodes::End:
                ScrollToBottom(); 
                break;

            case KeyCodes::Right:
                LineRight();
                break;

            case KeyCodes::Left:
                LineLeft();
                break;

            case KeyCodes::Down:
                LineDown();
                break;

            case KeyCodes::Up:
                LineUp();
                break;

            default:
                break;
        }
    }

    void ScrollableView::OnMouseWheelChanged(MouseWheelEventArgs& e)
    {
        UIElement::OnMouseWheelChanged(e);

        switch(e.Direction)
        {
            case MouseWheelDirection::Normal:
                SetVerticalOffset(_scrollInfo.VerticalOffset - e.ScrolledByY * _scrollStep);
                break;

            case MouseWheelDirection::Flipped:
                SetHorizontalOffset(_scrollInfo.HorizontalOffset - e.ScrolledByX * _scrollStep);
                break;

            default:
                break;
        }

        e.Handled = true;
    }

    FSize ScrollableView::MeasureCore(FSize availableSize)
    {
        FSize desiredSize = UIElement::MeasureCore(availableSize);

        // Max offset calculation
        auto verticalScrollBarWidth = _verticalScrollBar->GetDesiredSize().Width;
        auto horizontalScrollBarHeight = _horizontalScrollBar->GetDesiredSize().Height;

        FSize viewport =
        {
            .Width = std::min(desiredSize.Width, availableSize.Width) - verticalScrollBarWidth,
            .Height = std::min(desiredSize.Height, availableSize.Height) - horizontalScrollBarHeight
        };

        FSize extent = _content->GetDesiredSize();

        auto dx = extent.Width - viewport.Width;
        auto dy = extent.Height - viewport.Height;

        _scrollInfo.Viewport = viewport;
        _scrollInfo.Extent = extent;
        _scrollInfo.MaxHorizontalOffset = dy > 0.0f ? dx : std::max(0.0f, dx - verticalScrollBarWidth);
        _scrollInfo.MaxVerticalOffset = dx > 0.0f ? dy : std::max(0.0f, dy - horizontalScrollBarHeight);

        UpdateScrollBarsViewports();

        return viewport == extent ? extent : desiredSize;
    }

    FSize ScrollableView::MeasureContent(FSize availableSize)
    {
        // Measure vertical/horizontal scrollbars and content
        for(auto& child : GetChildren())
        {
            child->Measure(availableSize);
        }

        FSize size {};
        size.Width += _verticalScrollBar->GetDesiredSize().Width;
        size.Height += _horizontalScrollBar->GetDesiredSize().Height;
        size += _content->GetDesiredSize();

        return size;
    }

    void ScrollableView::ArrangeContent(FRect rect)
    {
        FRect remainingRect = rect;

        auto verticalScrollBarWidth = _verticalScrollBar->GetDesiredSize().Width;
        auto horizontalScrollBarHeight = _horizontalScrollBar->GetDesiredSize().Height;		

        // Vertical ScrollBar
        float width = _scrollInfo.MaxVerticalOffset > 0.0f ? std::min(verticalScrollBarWidth, remainingRect.w) : 0.0f;
        _verticalScrollBar->Arrange({
            .x = remainingRect.x + remainingRect.w - width,
            .y = remainingRect.y,
            .w = width,
            .h = remainingRect.h
        });

        remainingRect.w -= width;

        // Horizontal ScrollBar
        float height = _scrollInfo.MaxHorizontalOffset > 0.0f ? std::min(horizontalScrollBarHeight, remainingRect.h) : 0.0f;
        _horizontalScrollBar->Arrange({
            .x = remainingRect.x,
            .y = remainingRect.y + remainingRect.h - height,
            .w = remainingRect.w,
            .h = height
        });

        remainingRect.h -= height;

        // Content
        _content->Arrange(remainingRect);
    }

    void ScrollableView::BuildTemplate()
    {
        _verticalScrollBar = New<ScrollBar>();
        _verticalScrollBar->SetName("VerticalScrollBar");
        _verticalScrollBar->SetOrientation(Orientation::Vertical);
        _verticalScrollBar->ValueChanged += [this](RangeBase& sender, float value)
        {
            SetVerticalOffset(value);
        };

        _horizontalScrollBar = New<ScrollBar>();
        _horizontalScrollBar->SetName("HorizontalScrollBar");
        _horizontalScrollBar->SetOrientation(Orientation::Horizontal);
        _horizontalScrollBar->ValueChanged += [this](RangeBase& sender, float value)
        {
            SetHorizontalOffset(value);
        };

        _content = New<ScrollContentPresenter>(_scrollInfo);
        _content->PropertyChanged += [this](ObservableObject& sender, PropertyBase& property)
        {
            if(property == ContentUIElement::ContentProperty)
            {
                OnPropertyChanged(ContentProperty);
            }
            else if(property == ContentUIElement::ContentTemplateProperty)
            {
                OnPropertyChanged(ContentTemplateProperty);
            }
        };

        AddChild(_verticalScrollBar);
        AddChild(_horizontalScrollBar);
        AddChild(_content);
    }

    void ScrollableView::UpdateScrollBarsViewports()
    {
        auto extent = GetExtent();
        auto viewport = GetViewport();
        auto maxVerticalOffset = GetMaxVerticalOffset();
        auto maxHorizontalOffset = GetMaxHorizontalOffset();

        _verticalScrollBar->SetViewportSize(viewport.Height / extent.Height);
        _verticalScrollBar->SetMaxValue(maxVerticalOffset);

        _horizontalScrollBar->SetViewportSize(viewport.Width / extent.Width);
        _horizontalScrollBar->SetMaxValue(maxHorizontalOffset);
    }
}

