#include "Slider.h"
#include "Track.h"
#include "../Buttons/RepeatButton.h"

namespace Sgl::UIElements
{
    Slider::Slider()
    {
        SetName("Slider");
        BuildTemplate();
    }

    void Slider::OnValueChanged(float value)
    {
        RangeBase::OnValueChanged(value);
        _track->SetFillRatio(GetRelativeValue());
    }

    void Slider::OnPropertyChanged(PropertyBase& property)
    {
        RangeBase::OnPropertyChanged(property);

        if(property == OrientationProperty)
        {
            ValueSourceScope scope(_track, ValueSource::Inheritance);
            _track->SetOrientation(GetOrientation());
        }
    }

    void Slider::BuildTemplate()
    {
        _track = New<Track>();

        _button = New<RepeatButton>();
        _button->SetInterval(25);
        _button->SetDelay(150);
        _button->SetContent(_track);
        _button->Click += [this](Button& sender, EventArgs e)
        {
            float x = 0, y = 0;
            SDL_GetMouseState(&x, &y);

            auto value = ValueAtPosition(x, y);
            SetValue(value);
        };

        AddChild(_button);
    }

    float Slider::ValueAtPosition(float x, float y) const
    {
        auto bounds = GetBounds();
        return GetOrientation() == Orientation::Horizontal
            ? (GetMaxValue() - GetMinValue()) * (x - bounds.x) / bounds.w
            : (GetMaxValue() - GetMinValue()) * (1.0f - (y - bounds.y) / bounds.h);
    }
}