#include "ItemsView.h"
#include "../Panels/StackPanel.h"
#include "../ContentUIElement.h"
#include "../ScrollableView.h"

namespace Sgl::UIElements
{
    ItemsView::ItemsView()
    {
        _presenter = New<ScrollableView>();
        _presenter->SetName("ItemsPresenter");
        _presenter->AddObserver(ScrollableView::ContentProperty, [this](Ref<ObservableObject> content)
        {
            OnPropertyChanged(ItemsPanelProperty);
        });

        SetName("ItemsView");
        SetItemsPanel(New<StackPanel>());
        AddChild(_presenter);
    }

    ItemsView::~ItemsView() = default;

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

        if(SetProperty(ItemsSourceProperty, _source, value))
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

    size_t ItemsView::GetItemsCount() const
    {
        auto panel = GetItemsPanel();
        return panel ? panel->GetChildren().Count() : 0;
    }

    void ItemsView::OnPropertyChanged(PropertyBase& property)
    {
        UIElement::OnPropertyChanged(property);

        if(property == ItemsSourceProperty)
        {
            OnItemsSourceChanged();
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

    Ref<ContentUIElement> ItemsView::CreateItemDecorator() const
    {
        return nullptr;
    }

    void ItemsView::OnItemsSourceChanged()
    {
        CreateItems();
    }

    void ItemsView::CreateItems()
    {
        auto panel = GetItemsPanel();

        if(!panel || !_source)
        {
            return;
        }

        auto count = _source->Count();

        auto& children = panel->GetChildren();
        children.Clear();
        children.Reserve(count);
                
        for(size_t i = 0; i < count; i++)
        {
            if(auto item = BuildItem(i))
            {
                children.Add(item);
            }
        }
    }

    Ref<UIElement> ItemsView::BuildItem(size_t index) const
    {
        if(auto child = _source->Build(index))
        {
            if(auto itemDecorator = CreateItemDecorator())
            {
                itemDecorator->SetContent(child);
                return itemDecorator;
            }
            else
            {
                return child;
            }
        }

        return nullptr;
    }

    void ItemsView::OnItemsSourceChanged(IItemsSource& sender, const CollectionChangedEventArgs& e)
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
                    panel->GetChildren().Insert(index, BuildItem(index));
                }

                break;
            }

            case CollectionChangedAction::Remove:
            {
                for(size_t i = 0; i < e.Count; i++)
                {
                    auto index = e.Index + i;
                    panel->GetChildren().RemoveAt(index);
                }

                break;
            }

            case CollectionChangedAction::Replace:
            {
                for(size_t i = 0; i < e.Count; i++)
                {
                    auto index = e.Index + i;
                    panel->GetChildren().SetElementAt(index, BuildItem(index));
                }

                break;
            }

            case CollectionChangedAction::Move:
            {
                panel->GetChildren().Move(e.OldIndex, e.Index);
                break;
            }

            case CollectionChangedAction::Reset:
            {
                CreateItems();
                break;
            }
        }

        OnItemsSourceChanged(e);
    }
}