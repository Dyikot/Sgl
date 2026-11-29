#pragma once

#include "Panel.h"

namespace Sgl::UIElements
{
    class StackPanel : public Panel
    {
    public:
        StackPanel();

        void SetSpacing(float value);
        float GetSpacing() const { return _spacing; }

        void SetOrientation(Orientation value);
        Orientation GetOrientation() const { return _orientation; }

        static inline StyleableProperty SpacingProperty { &SetSpacing, &GetSpacing };
        static inline StyleableProperty OrientationProperty { &SetOrientation, &GetOrientation };
    protected:
        void OnPropertyChanged(PropertyBase& property) override;
        FSize MeasureContent(FSize availableSize) override;
        void ArrangeContent(FRect rect) override;
    private:
        float _spacing = 0;
        Orientation _orientation = Orientation::Vertical;

        ValueSource _spacingSource {};
        ValueSource _orientationSource {};
    };
}