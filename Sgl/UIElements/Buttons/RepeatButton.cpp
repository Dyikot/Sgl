#include "RepeatButton.h"

namespace Sgl::UIElements
{
    RepeatButton::RepeatButton()
    {
        SetName("RepeatButton");
    }

    void RepeatButton::SetDelay(uint32_t value)
    {
        SetProperty(DelayProperty, _delay, value, _delaySource);
    }

    void RepeatButton::SetInterval(uint32_t value)
    {
        SetProperty(IntervalProperty, _interval, value, _intervalSource);
    }

    void RepeatButton::OnPropertyChanged(PropertyBase& property)
    {
        Button::OnPropertyChanged(property);

        if(property == IntervalProperty || property == DelayProperty)
        {
            ResetTimer();
        }
    }

    void RepeatButton::OnMouseDown(MouseClickEventArgs& e)
    {
        Button::OnMouseDown(e);

        if(e.Button == MouseButton::Left)
        {
            StartTimer();
        }
    }

    void RepeatButton::OnMouseUp(MouseClickEventArgs& e)
    {
        Button::OnMouseUp(e);

        if(e.Button == MouseButton::Left)
        {
            ResetTimer();
        }
    }

    void RepeatButton::StartTimer()
    {
        _timer.emplace(_interval, _delay);
        _timer->Tick += [this](DispatcherTimer& sender, EventArgs e)
        {
            OnClick();
        };

        _timer->Start();
    }

    void RepeatButton::ResetTimer()
    {
        if(_timer)
        {
            _timer.reset();
        }
    }
}

