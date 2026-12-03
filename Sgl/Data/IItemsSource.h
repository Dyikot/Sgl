#pragma once

#include "../Base/Ref.h"
#include "../Base/Event.h"

namespace Sgl
{
    class UIElement;

    enum class CollectionChangedAction
    {
        Add, Remove, Replace, Move, Reset
    };

    struct ItemsSourceChangedEventArgs
    {
        CollectionChangedAction Action;
        size_t Index;
        size_t Count;
        size_t OldIndex;

        static ItemsSourceChangedEventArgs Added(size_t index, size_t count = 1);
        static ItemsSourceChangedEventArgs Removed(size_t index, size_t count = 1);
        static ItemsSourceChangedEventArgs Replaced(size_t index, size_t count = 1);
        static ItemsSourceChangedEventArgs Moved(size_t oldIndex, size_t newIndex);
        static ItemsSourceChangedEventArgs Reset();
    };

    class IItemsSource : public RefCounted
    {
    public:
        using ChangedEventHandler = EventHandler<IItemsSource, const ItemsSourceChangedEventArgs&>;
    public:
        Event<ChangedEventHandler> Changed;

        virtual size_t Count() const = 0;
        virtual Ref<UIElement> Build(size_t index) const = 0;
    };
}