#include "Selector.h"
#include "../Panels/Panel.h"

namespace Sgl::UIElements
{
    void Selector::SetSelectedIndex(int value)
    {
        value = std::max(value, UnselectedIndex);
        SetProperty(SelectedIndexProperty, _selectedIndex, value);
    }

    int Selector::GetSelectedIndex() const
    {
        return _selectedIndex;
    }

    Ref<UIElement> Selector::GetSelectedItem() const
    {
        return _selectedItem;
    }

    void Selector::OnPropertyChanged(PropertyBase& property)
    {
        ItemsView::OnPropertyChanged(property);

        if(property == SelectedIndexProperty)
        {
            SetSelectedItemFromIndex();
        }
    }

    void Selector::OnItemsSourceChanged()
    {
        ItemsView::OnItemsSourceChanged();
        SetSelectedItemFromIndex();
    }

    void Selector::OnItemsSourceChanged(const CollectionChangedEventArgs& e)
    {
        switch(e.Action)
        {
            case CollectionChangedAction::Add:
            {
                if(e.Index <= _selectedIndex)
                {
                    SetSelectedIndex(_selectedIndex + e.Count);
                }

                break;
            }

            case CollectionChangedAction::Remove:
            {
                if(e.Index < _selectedIndex)
                {
                    if(e.Index + e.Count <= _selectedIndex)
                    {
                        SetSelectedIndex(_selectedIndex - e.Count);
                    }
                    else
                    {
                        SetSelectedIndex(UnselectedIndex);
                    }
                }
                else if(e.Index == _selectedIndex)
                {
                    SetSelectedIndex(UnselectedIndex);
                }

                break;
            }

            case CollectionChangedAction::Replace:
            {
                if(e.Index <= _selectedIndex && e.Index + e.Count > _selectedIndex)
                {
                    SetSelectedItemFromIndex();
                }

                break;
            }

            case CollectionChangedAction::Move:
            {
                if(e.Index == _selectedIndex)
                {
                    SetSelectedIndex(e.OldIndex);
                }
                else if(e.OldIndex == _selectedIndex)
                {
                    SetSelectedIndex(e.Index);
                }

                break;
            }

            case CollectionChangedAction::Reset:
            {
                SetSelectedIndex(UnselectedIndex);
                break;
            }
        }
    }

    void Selector::SetSelectedItem(Ref<UIElement> value)
    {
        if(_selectedItem)
        {
            _selectedItem->States.Reset(OnSelected);
        }

        _selectedItem = std::move(value);

        if(_selectedItem)
        {
            _selectedItem->States.Set(OnSelected);
        }
    }

    void Selector::SetSelectedItemFromIndex()
    {
        auto panel = GetItemsPanel();

        if(!panel)
        {
            return;
        }

        auto& children = panel->GetChildren();

        if(_selectedIndex != UnselectedIndex && _selectedIndex < children.Count())
        {
            SetSelectedItem(children[_selectedIndex]);
        }
        else
        {
            SetSelectedItem(nullptr);
        }
    }
}

