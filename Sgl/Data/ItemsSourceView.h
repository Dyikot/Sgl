#pragma once

#include <numeric>
#include <algorithm>
#include "ObservableItemsSource.h"

namespace Sgl
{
    enum class SortOrder
    {
        None, 
        Ascending,
        Descending
    };

    template<typename T>
    class ItemsSourceView : public IItemsSource
    {
    public:
        explicit ItemsSourceView(Ref<ObservableItemsSource<T>> items):
            _items(std::move(items))
        {
            _items->Changed += MethodEventHandler(&ItemsSourceView::OnItemsChanged, this);
            FillInidices();
        }

        ~ItemsSourceView()
        {
            _items->Changed -= MethodEventHandler(&ItemsSourceView::OnItemsChanged, this);
        }

        size_t Count() const override
        {
            return _indices.size();
        }

        Ref<UIElement> Build(size_t index) const override
        {
            return _items->Build(_indices[index]);
        }

        void Refresh()
        {
            Changed.Invoke(*this, CollectionChangedEventArgs::Reset());
        }

        void SetSortOrder(SortOrder sortOrder)
        {
            _sortOrder = sortOrder;
            ApplyRules();
        }

        void SetFilter(Predicate<const T&> filter)
        {
            _filter = std::move(filter);
            ApplyRules();
        }
        
    private:
        void FillInidices()
        {
            _indices.resize(_items->Count());
            std::iota(_indices.begin(), _indices.end(), 0);
        }

        void Filter()
        {
            if(!_filter)
            {
                return;
            }

            std::erase_if(_indices, [this](size_t i) { return !_filter(_items->GetElementAt(i)); });
        }

        void Sort()
        {
            auto projection = [this](size_t i) { return _items->GetElementAt(i); };

            switch(_sortOrder)
            {
                case SortOrder::None:
                {
                    std::ranges::sort(_indices);
                    break;
                }

                case SortOrder::Ascending:
                {
                    std::ranges::sort(_indices, std::ranges::less(), projection);
                    break;
                }

                case SortOrder::Descending:
                {
                    std::ranges::sort(_indices, std::ranges::greater(), projection);
                    break;
                }
            }
        }

        void ApplyRules()
        {
            Filter();
            Sort();
            Refresh();
        }

        void OnItemsChanged(IItemsSource& sender, const CollectionChangedEventArgs& e)
        {
            auto filterItemAt = [this](size_t i) { return _filter(_items->GetElementAt(i)); };
            bool changed = false;

            switch(e.Action)
            {
                case CollectionChangedAction::Add:
                {
                    for(size_t i = 0; i < e.Count; i++)
                    {
                        auto index = e.Index + i;

                        if(filterItemAt(index))
                        {
                            changed = true;
                            _indices.push_back(index);
                        }
                    }

                    break;
                }

                case CollectionChangedAction::Remove:
                {
                    for(size_t i = 0; i < e.Count; i++)
                    {
                        auto index = e.Index + i;
                        changed |= std::erase(_indices, index) > 0;
                    }

                    break;
                }

                case CollectionChangedAction::Replace:
                {
                    for(size_t i = 0; i < e.Count; i++)
                    {
                        auto index = e.Index + i;
                        auto it = std::ranges::find(_indices, index);
                        bool contains = it != _indices.end();
                        bool satisfy = filterItemAt(index);

                        if(!contains && satisfy)
                        {
                            changed = true;
                            _indices.push_back(index);
                        }
                        else if(contains && !satisfy)
                        {
                            changed = true;
                            _indices.erase(it);
                        }
                    }

                    break;
                }

                case CollectionChangedAction::Move:
                {
                    break;
                }

                case CollectionChangedAction::Reset:
                {
                    FillInidices();
                    changed = true;
                    break;
                }
            }

            if(changed)
            {
                Sort();
                Refresh();
            }
        }

    private:
        std::vector<size_t> _indices;
        Ref<ObservableItemsSource<T>> _items;
        Predicate<const T&> _filter;
        SortOrder _sortOrder = SortOrder::None;
    };
}