#include "IItemsSource.h"

namespace Sgl
{
    ItemsSourceChangedEventArgs ItemsSourceChangedEventArgs::Added(size_t index, size_t count)
    {
        return ItemsSourceChangedEventArgs(CollectionChangedAction::Add, index, count);
    }

    ItemsSourceChangedEventArgs ItemsSourceChangedEventArgs::Removed(size_t index, size_t count)
    {
        return ItemsSourceChangedEventArgs(CollectionChangedAction::Remove, index, count);
    }

    ItemsSourceChangedEventArgs ItemsSourceChangedEventArgs::Replaced(size_t index, size_t count)
    {
        return ItemsSourceChangedEventArgs(CollectionChangedAction::Replace, index, count);
    }

    ItemsSourceChangedEventArgs ItemsSourceChangedEventArgs::Moved(size_t oldIndex, size_t newIndex)
    {
        return ItemsSourceChangedEventArgs(CollectionChangedAction::Move, newIndex, 1, oldIndex);
    }

    ItemsSourceChangedEventArgs ItemsSourceChangedEventArgs::Reset()
    {
        return ItemsSourceChangedEventArgs(CollectionChangedAction::Reset, 0, 0, 0);
    }
}

