#pragma once

#include "../UIElement.h"
#include "../../Data/IItemsSource.h"

namespace Sgl
{
    class Panel;
    class ContentUIElement;
}

namespace Sgl::UIElements
{
    class ItemsView : public UIElement
    {
    public:
        ItemsView();
        ~ItemsView();

        void SetItemsPanel(Ref<Panel> value);
        Ref<Panel> GetItemsPanel() const;

        void SetItemsSource(Ref<IItemsSource> value);
        Ref<IItemsSource> GetItemsSource() const { return _source; }

        static inline DirectProperty ItemsPanelProperty { &SetItemsPanel, &GetItemsPanel };
        static inline DirectProperty ItemsSourceProperty { &SetItemsSource, &GetItemsSource };
    protected:
        void OnPropertyChanged(PropertyBase& property) override;
        FSize MeasureContent(FSize availableSize) override;
        void ArrangeContent(FRect rect) override;
    private:
        void CreateItems();
        void OnItemsSourceChanged(IItemsSource& sender, const CollectionChangedEventArgs& e);
    private:
        Ref<ContentUIElement> _presenter;
        Ref<IItemsSource> _source;
    };
}