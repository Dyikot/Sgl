#pragma once

#include "../UIElement.h"

namespace Sgl
{
    class Panel;

    class Panel : public UIElement
    {
    public:
        Panel();

        UIElementsCollection& GetChildren();
        const UIElementsCollection& GetChildren() const;
    protected:
        FSize MeasureContent(FSize availableSize) override;
        void ArrangeContent(FRect rect) override;

        friend class UIElementsCollection;
    };
}