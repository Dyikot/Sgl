#include "ItemsView.h"
#include "../Panels/StackPanel.h"
#include "../ContentUIElement.h"

namespace Sgl::UIElements
{
    ItemsView::ItemsView()
    {
        _presenter = New<ContentUIElement>();
        _presenter->SetName("ItemsPresenter");

        SetName("ItemsView");
        SetItemsPanel(New<StackPanel>());
        AddChild(_presenter);
    }

    void ItemsView::SetItemsPanel(Ref<Panel> value)
    {
        _presenter->SetContent(value);
    }

    Ref<Panel> ItemsView::GetItemsPanel() const
    {
        return _presenter->GetContent().As<Panel>();
    }

    void ItemsView::SetItemsSource(Ref<IItemsSource> value)
    {
        auto source = _source;

        if(SetProperty(ItemsSourceProperty, _source, value, _sourceSource))
        {
            if(source)
            {
                source->Changed -= MethodEventHandler(&ItemsView::OnItemsSourceChanged, this);
            }

            if(_source)
            {
                _source->Changed += MethodEventHandler(&ItemsView::OnItemsSourceChanged, this);
            }
        }
    }

    void ItemsView::OnPropertyChanged(PropertyBase& property)
    {
        UIElement::OnPropertyChanged(property);

        if(property == ItemsSourceProperty)
        {
            CreateItems();
        }
    }

    FSize ItemsView::MeasureContent(FSize availableSize)
    {
        _presenter->Measure(availableSize);
        return _presenter->GetDesiredSize();
    }

    void ItemsView::ArrangeContent(FRect rect)
    {
        _presenter->Arrange(rect);
    }

    void ItemsView::CreateItems()
    {
        auto panel = GetItemsPanel();

        if(!panel || !_source)
        {
            return;
        }

        panel->Children.Clear();
                
        for(size_t i = 0; i < _source->Count(); i++)
        {
            if(auto child = _source->Build(i))
            {
                panel->Children.Add(child);
            }
        }
    }

    void ItemsView::OnItemsSourceChanged(IItemsSource& sender, const ItemsSourceChangedEventArgs& e)
    {
        auto panel = GetItemsPanel();

        if(!panel)
        {
            return;
        }

        switch(e.Action)
        {
            case CollectionChangedAction::Add:
            {
                for(size_t i = 0; i < e.Count; i++)
                {
                    auto index = e.Index + i;
                    panel->Children.Insert(index, sender.Build(index));
                }

                break;
            }

            case CollectionChangedAction::Remove:
            {
                for(size_t i = 0; i < e.Count; i++)
                {
                    auto index = e.Index + i;
                    panel->Children.RemoveAt(index);
                }

                break;
            }

            case CollectionChangedAction::Replace:
            {
                for(size_t i = 0; i < e.Count; i++)
                {
                    auto index = e.Index + i;
                    panel->Children.SetElementAt(index, sender.Build(index));
                }

                break;
            }

            case CollectionChangedAction::Move:
            {
                panel->Children.Move(e.OldIndex, e.Index);
                break;
            }

            case CollectionChangedAction::Reset:
            {
                CreateItems();
                break;
            }
        }
    }
}