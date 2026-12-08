#pragma once

#include "../Base/Media/Font.h"
#include "UIElement.h"

namespace Sgl::UIElements
{
    class TextBlock : public UIElement
    {
    public:
        TextBlock();

        void SetText(const std::string& value);
        const std::string& GetText() const { return _text; }

        void SetFontSize(float value);
        float GetFontSize() const { return _fontInfo.size; }

        void SetFontOutline(int value);
        int GetFontOutline() const { return _fontInfo.outline; }

        void SetFontFamily(FontFamily value);
        FontFamily GetFontFamily() const { return _fontInfo.family; }

        void SetFlowDirection(FlowDirection value);
        FlowDirection GetFlowDirection() const { return _fontInfo.flowDirection; }

        void SetFontStyle(FontStyle value);
        FontStyle GetFontStyle() const { return _fontInfo.style; }

        void SetForeground(Color value);
        Color GetForeground() const;

        void SetTextWrapping(TextWrapping value);
        TextWrapping GetTextWrapping() const { return _textWrapping; }

        void SetTextAlignment(TextAlignment value);
        TextAlignment GetTextAlignment() const { return _fontInfo.textAlignment; }

        void SetPadding(Thickness value);
        Thickness GetPadding() const { return _padding; }

        static inline StyleableProperty TextProperty { &SetText, &GetText };
        static inline StyleableProperty FontSizeProperty { &SetFontSize, &GetFontSize };
        static inline StyleableProperty FontOutlineProperty { &SetFontOutline, &GetFontOutline };
        static inline StyleableProperty FontFamilyProperty { &SetFontFamily, &GetFontFamily };
        static inline StyleableProperty FlowDirectionProperty { &SetFlowDirection, &GetFlowDirection };
        static inline StyleableProperty FontStyleProperty { &SetFontStyle, &GetFontStyle };
        static inline StyleableProperty ForegroundProperty { &SetForeground, &GetForeground };
        static inline StyleableProperty TextWrappingProperty { &SetTextWrapping, &GetTextWrapping };
        static inline StyleableProperty TextAlignmentProperty { &SetTextAlignment, &GetTextAlignment };
        static inline StyleableProperty PaddingProperty { &SetPadding, &GetPadding };
    protected:
        void OnRender(RenderContext& context) override;
        void OnPropertyChanged(PropertyBase& property) override;
        void InvalidateTextTexture();
        void OnDetachedFromLogicalTree() override;
        FSize MeasureContent(FSize availableSize) override;
        void ArrangeContent(FRect rect) override;
    private:
        void InvalidateFont();
        void SetTextBounds(FRect bounds);
        Texture& GetTextTexture(SDL_Renderer* renderer);
    private:
        std::string _text;
        FontInfo _fontInfo = 
        {
            .family = FontFamily::GetDefault(),
            .size = 16,
            .outline = 0,
            .style = FontStyle::Normal,
            .flowDirection = FlowDirection::LeftToRight,
            .textAlignment = TextAlignment::Left
        };
        
        Color _foreground = Colors::Black;
        TextWrapping _textWrapping = TextWrapping::NoWrap;
        Thickness _padding;

        ValueSource _textSource {};
        ValueSource _fontSizeSource {};
        ValueSource _outlineSource {};
        ValueSource _fontFamilySource {};
        ValueSource _flowDirectionSource {};
        ValueSource _fontStyleSource {};
        ValueSource _foregroundSource {};
        ValueSource _textWrappingSource {};
        ValueSource _textAlignmentSource {};
        ValueSource _paddingSource {};

        FRect _textBounds {};
        std::optional<Font> _font;
        Texture _textTexture;
    };
}