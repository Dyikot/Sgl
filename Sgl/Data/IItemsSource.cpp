#include "IItemsSource.h"

namespace Sgl
{
    CollectionChangedEventArgs CollectionChangedEventArgs::Added(size_t index, size_t count)
    {
        return CollectionChangedEventArgs(CollectionChangedAction::Add, index, count);
    }

    CollectionChangedEventArgs CollectionChangedEventArgs::Removed(size_t index, size_t count)
    {
        return CollectionChangedEventArgs(CollectionChangedAction::Remove, index, count);
    }

    CollectionChangedEventArgs CollectionChangedEventArgs::Replaced(size_t index, size_t count)
    {
        return CollectionChangedEventArgs(CollectionChangedAction::Replace, index, count);
    }

    CollectionChangedEventArgs CollectionChangedEventArgs::Moved(size_t oldIndex, size_t newIndex)
    {
        return CollectionChangedEventArgs(CollectionChangedAction::Move, newIndex, 1, oldIndex);
    }

    CollectionChangedEventArgs CollectionChangedEventArgs::Reset()
    {
        return CollectionChangedEventArgs(CollectionChangedAction::Reset, 0, 0, 0);
    }
}

