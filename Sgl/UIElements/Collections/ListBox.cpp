#include "ListBox.h"
#include "../Panels/Panel.h"

namespace Sgl::UIElements
{
    ListBoxItem::ListBoxItem()
    {
        SetName("ListBoxItem");
    }

    Ref<Style> ListBoxItem::CreateDefaultStyle() const
    {
        return New<ListBoxItemStyle>();
    }

    void ListBoxItem::OnMouseDown(MouseClickEventArgs& e)
    {
        ContentUIElement::OnMouseDown(e);

        if(e.Button == MouseButton::Left)
        {
            if(auto listbox = dynamic_cast<ListBox*>(FindParent("ListBox")))
            {
                listbox->NotifyItemClicked(Ref(this));
                e.Handled = true;
            }
        }
    }

    ListBox::ListBox()
    {
        SetName("ListBox");
        SetIsFocusable(true);
    }

    void ListBox::NotifyItemClicked(const Ref<ListBoxItem>& item)
    {
        auto panel = GetItemsPanel();

        if(!panel)
        {
            return;
        }

        SetSelectedIndex(panel->GetChildren().IndexOf(item));
    }

    Ref<ContentUIElement> ListBox::CreateItemDecorator() const
    {
        return New<ListBoxItem>();
    }

    void ListBox::OnKeyDown(KeyEventArgs& e)
    {
        Selector::OnKeyDown(e);

        /*switch(e.Key)
        {
            case KeyCodes::Up:
            case KeyCodes::Left:
            {
                int itemsCount = GetItemsCount();
                int index = GetSelectedIndex();
                SetSelectedIndex(index <= 0 ? itemsCount - 1 : index - 1);
                e.Handled = true;
                break;
            }

            case KeyCodes::Down:
            case KeyCodes::Right:
            {
                int itemsCount = GetItemsCount();
                int nextIndex = (GetSelectedIndex() + 1) % itemsCount;
                SetSelectedIndex(nextIndex);
                e.Handled = true;
                break;
            }

            case KeyCodes::Home:
            {
                SetSelectedIndex(0);
                break;
            }

            case KeyCodes::End:
            {
                SetSelectedIndex(static_cast<int>(GetItemsCount()) - 1);
                break;
            }
        }*/
    }

    void ListBoxItemStyle::OnState(StyleContext& context, const VisualStateSet& states)
    {
        if(states.Has(Selector::OnSelected))
        {
            OnSelected(context);
        }

        UIElementStyle::OnState(context, states);
    }

    void ListBoxItemStyle::OnSelected(StyleContext& context)
    {
        context.Set(Renderable::BackgroundProperty, Colors::Blue);
    }
}
