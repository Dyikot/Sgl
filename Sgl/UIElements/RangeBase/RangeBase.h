#pragma once

#include "../UIElement.h"

namespace Sgl::UIElements
{
    class RangeBase : public UIElement
    {
    public:
        using ValueChangedEventHandler = EventHandler<RangeBase, float>;
    public:
        RangeBase() = default;

        Event<ValueChangedEventHandler> ValueChanged;

        void SetValue(float value);
        float GetValue() const { return _value; }

        void SetMinValue(float value);
        float GetMinValue() const { return _minValue; }

        void SetMaxValue(float value);
        float GetMaxValue() const { return _maxValue; }

        void SetOrientation(Orientation value);
        Orientation GetOrientation() const { return _orientation; }

        float GetRelativeValue() const;

        static inline StyleableProperty ValueProperty { &SetValue, &GetValue };
        static inline StyleableProperty MinValueProperty { &SetMinValue, &GetMinValue };
        static inline StyleableProperty MaxValueProperty { &SetMaxValue, &GetMaxValue };
        static inline StyleableProperty OrientationProperty { &SetOrientation, &GetOrientation };
    protected:
        void OnPropertyChanged(PropertyBase& property) override;
        virtual void OnValueChanged(float value);
        float ValueAtPosition(float x, float y) const;
        float Clamp(float value) const;
    private:
        float _minValue = 0;
        float _maxValue = 100;
        float _value = _minValue;
        Orientation _orientation = Orientation::Horizontal;

        ValueSource _minValueSource {};
        ValueSource _maxValueSource {};
        ValueSource _valueSource {};
        ValueSource _orientationSource {};
    };
}