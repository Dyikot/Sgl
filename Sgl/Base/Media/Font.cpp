#include "Font.h"
#include "../Logging.h"
#include "../Collections/FlatMap.h"

#include <stdexcept>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL_platform_defines.h>

namespace fs = std::filesystem;

namespace Sgl
{
    class FontFamily::Impl : public RefCounted
    {
    public:
        Impl(const fs::path& base, const std::string& name):
            Name(name)
        {
            if(base.empty())
            {
                throw std::invalid_argument("Font name must not be empty");
            }

            Source = (base / name).lexically_normal();
        }

        std::string Name;
        fs::path Source;
    };

    #ifdef SDL_PLATFORM_WIN32
    static constexpr auto FontsPath = "C:/Windows/Fonts/";
    static constexpr auto FontFileName = "segoeui.ttf";
    #elif SDL_PLATFORM_LINUX
    static constexpr auto FontsPath = "/usr/share/fonts/";
    static constexpr auto FontFileName = "DejaVuSans.ttf";
    #elif SDL_PLATFORM_MACOS
    static constexpr auto FontsPath = "/System/Library/Fonts/";
    static constexpr auto FontFileName = "Helvetica.ttf";
    #endif
    
    FontFamily::FontFamily(const std::string& fontFileName):
        FontFamily(FontsPath, fontFileName)
    {}

    FontFamily::FontFamily(const fs::path& basePath, const std::string& fontFileName):
        _impl(New<FontFamily::Impl>(basePath, fontFileName))
    {}

    FontFamily::FontFamily(const FontFamily& other):
        _impl(other._impl)
    {}

    FontFamily::FontFamily(FontFamily&& other) noexcept:
        _impl(std::move(other._impl))
    {}

    FontFamily::~FontFamily() = default;

    FontFamily FontFamily::GetDefault()
    {
        static FontFamily instance(FontsPath, FontFileName);
        return instance;
    }

    const fs::path& FontFamily::GetSource() const
    {
        return _impl->Source;
    }

    const std::string& FontFamily::GetName() const
    {
        return _impl->Name;
    }

    FontFamily& FontFamily::operator=(const FontFamily& other)
    {
        _impl = other._impl;
        return *this;
    }

    FontFamily& FontFamily::operator=(FontFamily&& other) noexcept
    {
        _impl = std::move(other._impl);
        return *this;
    }

    bool FontFamily::operator==(const FontFamily& other) const
    {
        return _impl == other._impl;
    }

    class FontFactory
    {
    public:
        static FontFactory& Instance()
        {
            static FontFactory instance;
            return instance;
        }

        TTF_Font* Create(const FontInfo& fontInfo)
        {
            if(auto font = _fonts.Find(fontInfo))
            {
                return *font;
            }

            if(auto font = _pool.Find({fontInfo.family, fontInfo.size}))
            {
                auto newFont = TTF_CopyFont(*font);
                Initialize(newFont, fontInfo);
                _fonts.Add(fontInfo, newFont);
                return newFont;
            }

            if(auto font = LoadFont(fontInfo))
            {
                Initialize(font, fontInfo);
                _pool.Add({ fontInfo.family, fontInfo.size }, font);
                _fonts.Add(fontInfo, font);
                return font;
            }
            else
            {
                Logging::LogError("Unable to create a font: {}", SDL_GetError());
                return nullptr;
            }
        }

        TTF_Font* Create(const FontFamily& fontFamily, float size)
        {
            return Create(FontInfo
            {
                .family = fontFamily,
                .size = size,
                .outline = 0,
                .style = FontStyle::Normal,
                .flowDirection = FlowDirection::LeftToRight,
                .textAlignment = TextAlignment::Left
            });
        }

    private:
        static TTF_Font* LoadFont(const FontInfo& fontInfo)
        {
            auto source = fontInfo.family.GetSource().u8string();
            return TTF_OpenFont(reinterpret_cast<const char*>(source.c_str()), fontInfo.size);            
        }

        static void Initialize(TTF_Font* font, const FontInfo& fontInfo)
        {
            TTF_SetFontStyle(font, static_cast<int>(fontInfo.style));
            TTF_SetFontOutline(font, fontInfo.outline);
            TTF_SetFontDirection(font, Convert(fontInfo.flowDirection));
            TTF_SetFontWrapAlignment(font, Convert(fontInfo.textAlignment));
        }

        static TTF_Direction Convert(FlowDirection flowDirection)
        {
            switch(flowDirection)
            {
                case FlowDirection::LeftToRight: return TTF_DIRECTION_LTR;
                case FlowDirection::RightToLeft: return TTF_DIRECTION_RTL;
                case FlowDirection::BottomToTop: return TTF_DIRECTION_BTT;
                case FlowDirection::TopToBottom: return TTF_DIRECTION_TTB;
                default:                         return TTF_DIRECTION_INVALID;
            }
        }

        static TTF_HorizontalAlignment Convert(TextAlignment textAlignment)
        {
            switch(textAlignment)
            {
                case TextAlignment::Left:   return TTF_HORIZONTAL_ALIGN_LEFT;
                case TextAlignment::Center: return TTF_HORIZONTAL_ALIGN_CENTER;
                case TextAlignment::Right:  return TTF_HORIZONTAL_ALIGN_RIGHT;
                default:                    return TTF_HORIZONTAL_ALIGN_INVALID;
            }
        }

    private:
        FlatMap<FontInfo, TTF_Font*> _fonts;
        FlatMap<std::pair<FontFamily, float>, TTF_Font*> _pool;
    };

    Font::Font(const FontInfo& fontInfo):
        _impl(FontFactory::Instance().Create(fontInfo))
    {
    }

    Font::Font(const FontFamily& fontFamily, float size)
    {
        
    }

    Font::Font(const Font& other):
        _impl(other._impl)
    {}

    Font::Font(Font&& other) noexcept:
        _impl(std::exchange(other._impl, nullptr))
    {}

    Size Font::GetTextSize(const std::string text) const
    {
        int width = 0, height = 0;
        TTF_GetStringSize(_impl, text.data(), text.length(), &width, &height);
        return Size(width, height);
    }

    Size Font::GetWrappedTextSize(const std::string text, int wrapWidth) const
    {
        int width = 0, height = 0;
        TTF_GetStringSizeWrapped(_impl, text.data(), text.length(), wrapWidth, &width, &height);
        return Size(width, height);
    }

    Font& Font::operator=(const Font& other)
    {
        _impl = other._impl;
        return *this;
    }

    Font& Font::operator=(Font&& other) noexcept
    {
        _impl = std::exchange(other._impl, _impl);
        return *this;
    }

    bool FontInfo::operator==(const FontInfo& other) const
    {
        return family == other.family && 
               size == other.size &&
               outline == other.outline &&
               style == other.style &&
               flowDirection == other.flowDirection &&
               textAlignment == other.textAlignment;
    }
}
