#pragma once

#include "Selector.h"
#include "../ContentUIElement.h"

namespace Sgl::UIElements
{
    class ListBoxItem : public ContentUIElement
    {
    public:
        ListBoxItem();

        bool IsSelected() const { return States.Has(Selector::OnSelected); }
    protected:
        Ref<Style> CreateDefaultStyle() const override;
        void OnMouseDown(MouseClickEventArgs& e) override;
    };

    class ListBox : public Selector
    {
    public:
        ListBox();

        void NotifyItemClicked(const Ref<ListBoxItem>& item);
    protected:
        Ref<ContentUIElement> CreateItemDecorator() const override;
        void OnKeyDown(KeyEventArgs& e) override;
    };

    class ListBoxItemStyle : public UIElementStyle
    {
    public:
        void OnState(StyleContext& context, const VisualStateSet& states) override;
    protected:
        virtual void OnSelected(StyleContext& context);
    };
}
