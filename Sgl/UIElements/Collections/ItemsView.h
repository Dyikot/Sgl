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
    class ScrollableView;

    class ItemsView : public UIElement
    {
    public:
        ItemsView();
        ~ItemsView();

        void SetItemsPanel(Ref<Panel> value);
        Ref<Panel> GetItemsPanel() const;

        void SetItemsSource(Ref<IItemsSource> value);
        Ref<IItemsSource> GetItemsSource() const { return _source; }

        size_t GetItemsCount() const;

        static inline DirectProperty ItemsPanelProperty { &SetItemsPanel, &GetItemsPanel };
        static inline DirectProperty ItemsSourceProperty { &SetItemsSource, &GetItemsSource };
    protected:
        void OnPropertyChanged(PropertyBase& property) override;
        FSize MeasureContent(FSize availableSize) override;
        void ArrangeContent(FRect rect) override;
        virtual Ref<ContentUIElement> CreateItemDecorator() const;
        virtual void OnItemsSourceChanged();
        virtual void OnItemsSourceChanged(const CollectionChangedEventArgs& e) {}
    private:
        void CreateItems();
        Ref<UIElement> BuildItem(size_t index) const;
        void OnItemsSourceChanged(IItemsSource& sender, const CollectionChangedEventArgs& e);
    private:
        Ref<ScrollableView> _presenter;
        Ref<IItemsSource> _source;
    };
}