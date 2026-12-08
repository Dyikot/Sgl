#pragma once

#include "ItemsView.h"

namespace Sgl::UIElements
{
    class Selector : public ItemsView
    {
    public:
        Selector() = default;

        void SetSelectedIndex(int value);
        int GetSelectedIndex() const;
        
        Ref<UIElement> GetSelectedItem() const;

        static constexpr int UnselectedIndex = -1;
        static inline const VisualState OnSelected = VisualState::Register("selected");
        static inline DirectProperty SelectedIndexProperty { &SetSelectedIndex, &GetSelectedIndex };
    protected:
        void OnPropertyChanged(PropertyBase& property) override;
        void OnItemsSourceChanged() override;
        void OnItemsSourceChanged(const CollectionChangedEventArgs& e) override;
    private:
        void SetSelectedItem(Ref<UIElement> value);
        void SetSelectedItemFromIndex();

        int _selectedIndex = UnselectedIndex;
        Ref<UIElement> _selectedItem;
    };
}
