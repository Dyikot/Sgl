#include "Renderable.h"
#include "../Base/Logging.h"

namespace Sgl
{
    void Renderable::SetCursor(Cursor value)
    {
        SetProperty(CursorProperty, _cursor, value, _cursorSource);
    }

    Cursor Renderable::GetCursor() const
    {
        return GetProperty(CursorProperty, _cursor);
    }

    void Renderable::SetBackground(const Brush& value)
    {
        SetProperty(BackgroundProperty, _background, value, _backgroundSource);
    }

    const Brush& Renderable::GetBackground() const
    {
        return GetProperty(BackgroundProperty, _background);
    }

    void Renderable::InvalidateRender()
    {
        if(_visualRoot)
        {
            _visualRoot->MarkDirty();
        }
    }

    void Renderable::OnPropertyChanged(PropertyBase& property)
    {
        Styleable::OnPropertyChanged(property);

        if(property == BackgroundProperty)
        {
            InvalidateRender();
            OnBackgroundChanged(GetBackground());
        }
        else if(property == CursorProperty)
        {
            OnCursorChanged(GetCursor());
        }
    }

    void Renderable::SetVisualRoot(IVisualRoot* visualRoot)
    {
        _visualRoot = visualRoot;
    }

    void Renderable::OnAttachedToLogicalTree()
    {
        if(auto renderable = dynamic_cast<Renderable*>(GetStylingParent()))
        {
            _visualRoot = renderable->GetVisualRoot();
        }

        Styleable::OnAttachedToLogicalTree();
    }

    void Renderable::OnDetachedFromLogicalTree()
    {
        Styleable::OnDetachedFromLogicalTree();
        _visualRoot = nullptr;
    }
}
