#include "TextBlock.h"
#include "../Layout/LayoutHelper.h"

namespace Sgl::UIElements
{
    TextBlock::TextBlock()
    {
        SetName("TextBlock");
    }

    void TextBlock::SetText(const std::string& value)
    {
        SetProperty(TextProperty, _text, value, _textSource);
    }

    void TextBlock::SetFontSize(float value)
    {
        SetProperty(FontSizeProperty, _fontInfo.size, value, _fontSizeSource);
    }

    void TextBlock::SetFontOutline(int value)
    {
        SetProperty(FontOutlineProperty, _fontInfo.outline, value, _outlineSource);
    }

    void TextBlock::SetFontFamily(FontFamily value)
    {
        SetProperty(FontFamilyProperty, _fontInfo.family, value, _fontFamilySource);
    }

    void TextBlock::SetFlowDirection(FlowDirection value)
    {
        SetProperty(FlowDirectionProperty, _fontInfo.flowDirection, value, _flowDirectionSource);
    }

    void TextBlock::SetFontStyle(FontStyle value)
    {
        SetProperty(FontStyleProperty, _fontInfo.style, value, _fontStyleSource);
    }

    void TextBlock::SetForeground(Color value)
    {
        SetProperty(ForegroundProperty, _foreground, value, _foregroundSource);
    }

    Color TextBlock::GetForeground() const
    {
        return GetProperty(ForegroundProperty, _foreground);
    }

    void TextBlock::SetTextWrapping(TextWrapping value)
    {
        SetProperty(TextWrappingProperty, _textWrapping, value, _textWrappingSource);
    }

    void TextBlock::SetTextAlignment(TextAlignment value)
    {
        SetProperty(TextAlignmentProperty, _fontInfo.textAlignment, value, _textAlignmentSource);
    }

    void TextBlock::SetPadding(Thickness value)
    {
        SetProperty(PaddingProperty, _padding, value, _paddingSource);
    }

    void TextBlock::OnRender(RenderContext& context)
    {
        if(auto& textTexture = GetTextTexture(context.GetRenderer()))
        {
            context.DrawTexture(textTexture, &_textBounds, nullptr);
        }
    }

    void TextBlock::OnPropertyChanged(PropertyBase& property)
    {
        UIElement::OnPropertyChanged(property);

        if(property == TextProperty)
        {
            InvalidateTextTexture();
            InvalidateMeasure();
        }
        else if(property == ForegroundProperty)
        {
            InvalidateTextTexture();
            InvalidateRender();
        }
        else if(property == PaddingProperty)
        {
            InvalidateMeasure();
        }
        else if(property == FontSizeProperty)
        {
            InvalidateFont();
            InvalidateTextTexture();
            InvalidateMeasure();
        }
        else if(property == TextAlignmentProperty)
        {
            InvalidateFont();
            InvalidateTextTexture();
            InvalidateMeasure();
        }
        else if(property == TextWrappingProperty)
        {
            InvalidateTextTexture();
            InvalidateMeasure();
        }
        else if(property == FontFamilyProperty)
        {
            InvalidateFont();
            InvalidateTextTexture();
            InvalidateMeasure();
        }
        else if(property == FontStyleProperty)
        {
            InvalidateFont();
            InvalidateTextTexture();
            InvalidateRender();
        }
        else if(property == FontOutlineProperty)
        {
            InvalidateFont();
            InvalidateTextTexture();
            InvalidateMeasure();
        }
        else if(property == FlowDirectionProperty)
        {
            InvalidateFont();
            InvalidateTextTexture();
            InvalidateMeasure();
        }
    }

    void TextBlock::InvalidateTextTexture()
    {
        _textTexture = nullptr;
    }

    void TextBlock::OnDetachedFromLogicalTree()
    {
        UIElement::OnDetachedFromLogicalTree();
        InvalidateTextTexture();
    }

    FSize TextBlock::MeasureContent(FSize availableSize)
    {
        if(_text.empty())
        {
            return FSize();
        }

        if(!_font)
        {
            _font.emplace(_fontInfo);
        }

        auto [width, height] = _textWrapping == TextWrapping::NoWrap
            ? _font->GetTextSize(_text)
            : _font->GetWrappedTextSize(_text, availableSize.Width);

        FSize size(width, height);
        SetTextBounds(FRect(0, 0, size.Width, size.Height));

        return Expand(size, _padding);
    }

    void TextBlock::ArrangeContent(FRect rect)
    {
        _textBounds.x = rect.x + _padding.Left;
        _textBounds.y = rect.y + _padding.Top;
    }

    void TextBlock::InvalidateFont()
    {
        _font.reset();
    }

    void TextBlock::SetTextBounds(FRect bounds)
    {
        if(_textBounds.w != bounds.w || _textBounds.h != bounds.h)
        {
            _textBounds = bounds;
            InvalidateTextTexture();
        }
    }

    Texture& TextBlock::GetTextTexture(SDL_Renderer* renderer)
    {
        if(!_textTexture && !_text.empty())
        {
            _textTexture = _textWrapping == TextWrapping::NoWrap
                ? Texture(renderer, FontQuality::Blended, *_font, GetText(), GetForeground())
                : Texture(renderer, FontQuality::Blended, *_font, GetText(), _textBounds.w, GetForeground());
        }

        return _textTexture;
    }
}