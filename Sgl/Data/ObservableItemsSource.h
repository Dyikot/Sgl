#pragma once

#include <vector>
#include <algorithm>

#include "../Base/Delegate.h"
#include "IItemsSource.h"

namespace Sgl
{
    template<typename T>
    class ObservableItemsSource : public IItemsSource
    {
    public:
        using ItemTemplate = Func<Ref<UIElement>, const T&>;
    public:
        explicit ObservableItemsSource(ItemTemplate itemTemplate):
            _itemTemplate(std::move(itemTemplate))
        {
        }

        ObservableItemsSource(std::vector<T> items, ItemTemplate itemTemplate):
            _items(std::move(items)),
            _itemTemplate(std::move(itemTemplate))
        {
        }

        ObservableItemsSource(const ObservableItemsSource& other) = default;
        ObservableItemsSource(ObservableItemsSource&& other) = default;

        auto begin() const { return _items.begin(); }
        auto end() const { return _items.end(); }

        auto rbegin() const { return _items.rbegin(); }
        auto rend() const { return _items.rend(); }

        size_t Count() const noexcept override
        {
            return _items.size();
        }

        Ref<UIElement> Build(size_t index) const override
        {
            return _itemTemplate(_items[index]);
        }

        bool IsEmpty() const noexcept
        {
            return _items.empty();
        }

        void Add(const T& item)
        {
            _items.push_back(item);
            Changed.Invoke(*this, CollectionChangedEventArgs::Added(_items.size() - 1));
        }

        void Clear()
        {
            _items.clear();
            Changed.Invoke(*this, CollectionChangedEventArgs::Reset());
        }

        bool Contains(const T& item) const
        {
            return std::ranges::find(_items, item) != _items.end();
        }

        int IndexOf(const T& item) const
        {
            auto it = std::ranges::find(_items, item);
            return it != _items.end() ? static_cast<int>(it - _items.begin()) : -1;
        }

        void Insert(size_t index, const T& item)
        {
            _items.insert(_items.begin() + index, item);
            Changed.Invoke(*this, CollectionChangedEventArgs::Added(index));
        }

        bool Remove(const T& item)
        {
            auto it = std::ranges::find(_items, item);
            if(it != _items.end())
            {
                RemoveAt(static_cast<size_t>(it - _items.begin()));
                return true;
            }

            return false;
        }

        void RemoveAt(size_t index)
        {
            _items.erase(_items.begin() + index);
            Changed.Invoke(*this, CollectionChangedEventArgs::Removed(index));
        }

        void SetElementAt(size_t index, const T& item)
        {
            _items[index] = item;
            Changed.Invoke(*this, CollectionChangedEventArgs::Replaced(index));
        }

        void Swap(size_t oldIndex, size_t newIndex)
        {
            std::swap(_items[oldIndex], _items[newIndex]);
            Changed.Invoke(*this, CollectionChangedEventArgs::Moved(oldIndex, newIndex));
        }

        const T& GetElementAt(size_t index) const
        {
            return _items.at(index);
        }

        const T& operator[](size_t index) const
        {
            return _items[index];
        }

    private:
        std::vector<T> _items;
        ItemTemplate _itemTemplate;
    };
}