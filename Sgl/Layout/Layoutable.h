#pragma once

#include <type_traits>

#include "../Base/Primitives.h"
#include "../Render/Renderable.h"
#include "Layout.h"

namespace Sgl
{
    class Layoutable : public Renderable
    {
    public:
        Layoutable() = default;

        void SetWidth(float value);
        float GetWidth() const { return _width; }

        void SetHeight(float value);
        float GetHeight() const { return _height; }

        void SetMinWidth(float value);
        float GetMinWidth() const { return _minWidth; }

        void SetMinHeight(float value);
        float GetMinHeight() const { return _minHeight; }

        void SetMaxWidth(float value);
        float GetMaxWidth() const { return _maxWidth; }

        void SetMaxHeight(float value);
        float GetMaxHeight() const { return _maxHeight; }		

        void SetMargin(Thickness value);
        Thickness GetMargin() const { return _margin; }

        void SetIsVisible(bool value);
        bool IsVisible() const { return _isVisible; }

        void SetVerticalAlignment(VerticalAlignment value);
        VerticalAlignment GetVerticalAlignment() const { return _verticalAlignment; }

        void SetHorizontalAlignment(HorizontalAlignment value);
        HorizontalAlignment GetHorizontalAlignment() const { return _horizontalAlignment; }
            
        Layoutable* GetLayoutableParent() const { return _layotableParent; }

        template<typename T>
        T& GetLayoutContext() requires (sizeof(T) <= 32) && std::is_trivially_destructible_v<T>
        {
            return reinterpret_cast<T&>(_layoutContext);
        }

        FSize GetDesiredSize() const { return _desiredSize; }
        FRect GetBounds() const { return _bounds; }
        bool NeedsArrange() const { return !_isArrangeValid; }
        bool NeedsMeasure() const { return !_isMeasureValid; }

        void Arrange(FRect rect);
        void Measure(FSize availableSize);
        virtual void ArrangeCore(FRect rect);
        virtual FSize MeasureCore(FSize availableSize);
        void InvalidateArrange();
        void InvalidateMeasure();

        static inline StyleableProperty WidthProperty { &SetWidth, &GetWidth };
        static inline StyleableProperty HeightProperty { &SetHeight, &GetHeight };
        static inline StyleableProperty MinWidthProperty { &SetMinWidth, &GetMinWidth };
        static inline StyleableProperty MinHeightProperty { &SetMinHeight, &GetMinHeight };
        static inline StyleableProperty MaxWidthProperty { &SetMaxWidth, &GetMaxWidth };
        static inline StyleableProperty MaxHeightProperty { &SetMaxHeight, &GetMaxHeight };
        static inline StyleableProperty MarginProperty { &SetMargin, &GetMargin };
        static inline StyleableProperty IsVisibleProperty { &SetIsVisible, &IsVisible };
        static inline StyleableProperty VerticalAlignmentProperty { &SetVerticalAlignment, &GetVerticalAlignment };
        static inline StyleableProperty HorizontalAlignmentProperty { &SetHorizontalAlignment, &GetHorizontalAlignment };
    protected:
        ~Layoutable() = default;
        void OnPropertyChanged(PropertyBase& property) override;
        void SetParent(Styleable* parent) override;
        void OnAttachedToLogicalTree() override;
        void OnDetachedFromLogicalTree() override;
        virtual FSize MeasureContent(FSize availableSize) { return FSize(); }
        virtual void ArrangeContent(FRect rect) { }
    private:
        alignas(std::max_align_t) char _layoutContext[32] {};
        float _width = 0;
        float _height = 0;
        float _minWidth = 0;
        float _minHeight = 0;
        float _maxWidth = std::numeric_limits<float>::max();
        float _maxHeight = std::numeric_limits<float>::max();
        Thickness _margin;
        bool _isVisible = true;
        VerticalAlignment _verticalAlignment = VerticalAlignment::Stretch;
        HorizontalAlignment _horizontalAlignment = HorizontalAlignment::Stretch;
        Layoutable* _layotableParent = nullptr;

        FRect _bounds = {};
        FSize _desiredSize = {};

        bool _isArrangeValid = false;
        bool _isMeasureValid = false;

        ValueSource _widthSource {};
        ValueSource _heightSource {};
        ValueSource _minWidthSource {};
        ValueSource _minHeightSource {};
        ValueSource _maxWidthSource {};
        ValueSource _maxHeightSource {};
        ValueSource _marginSource {};
        ValueSource _isVisibleSource {};
        ValueSource _verticalAlignmentSource {};
        ValueSource _horizontalAlignmentSource {};
    };
}