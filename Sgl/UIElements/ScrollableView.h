#pragma once

#include "UIElement.h"
#include "../Data/IDataTemplate.h"

namespace Sgl
{
    class ContentUIElement;
}

namespace Sgl::UIElements
{
    class ScrollBar;

    struct ScrollInfo
    {
        float VerticalOffset;
        float HorizontalOffset;
        float MaxVerticalOffset;
        float MaxHorizontalOffset;
        FSize Viewport;
        FSize Extent;
    };

    class ScrollableView : public UIElement
    {
    public:
        using ScrollEventHandler = EventHandler<ScrollableView>;
    public:
        ScrollableView();

        void SetContent(const Ref<ObservableObject>& value);
        const Ref<ObservableObject>& GetContent() const;

        void SetContentTemplate(const Ref<IDataTemplate>& value);
        const Ref<IDataTemplate>& GetContentTemplate() const;

        void SetScrollStep(float value);
        float GetScrollStep() const;

        void SetHorizontalOffset(float value);
        float GetHorizontalOffset() const;

        void SetVerticalOffset(float value);
        float GetVerticalOffset() const;

        float GetMaxHorizontalOffset() const;
        float GetMaxVerticalOffset() const;

        FSize GetExtent() const;
        FSize GetViewport() const;

        void LineUp();
        void LineDown();
        void LineLeft();
        void LineRight();

        void ScrollToTop();
        void ScrollToBottom();
        void ScrollToLeft();
        void ScrollToRight();

        static inline DirectProperty ContentProperty { &SetContent, &GetContent };
        static inline DirectProperty ContentTemplateProperty { &SetContentTemplate, &GetContentTemplate };
        static inline DirectProperty ScrollStepProperty { &SetScrollStep, &GetScrollStep };
        static inline DirectProperty HorizontalOffsetProperty { &SetHorizontalOffset, &GetHorizontalOffset };
        static inline DirectProperty VerticalOffsetProperty { &SetVerticalOffset, &GetVerticalOffset };
    protected:
        void OnKeyDown(KeyEventArgs& e) override;
        void OnMouseWheelChanged(MouseWheelEventArgs& e) override;
        FSize MeasureCore(FSize availableSize) override;
        FSize MeasureContent(FSize availableSize) override;
        void ArrangeContent(FRect rect) override;
    private:
        void BuildTemplate();
        void UpdateScrollBarsViewports();
    private:
        ScrollInfo _scrollInfo {};
        float _scrollStep = 40;

        Ref<ScrollBar> _verticalScrollBar;
        Ref<ScrollBar> _horizontalScrollBar;
        Ref<ContentUIElement> _content;
    };
}