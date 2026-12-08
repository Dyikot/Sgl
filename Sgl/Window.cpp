#include "Window.h"

#include "Application.h"
#include "Base/Exceptions.h"
#include "Base/Logging.h"
#include "Styling/StyleContext.h"
#include "Base/Time/Timer.h"

namespace Sgl
{
    namespace
    {
        struct BackgroundVisitor
        {
            ITextureFactory* factory;

            RenderFragment operator()(Color color) const
            {
                return [color](RenderContext context, const FRect& rect)
                {
                    context.FillBackground(color);
                };
            }

            RenderFragment operator()(const ImageSource& imageSource) const
            {
                Texture texture = factory->Create(imageSource, false);
                return [texture](RenderContext context, const FRect& rect)
                {
                    context.DrawTexture(texture, nullptr, nullptr);
                };
            }
        };

        class TextureFactory : public ITextureFactory
        {
        public:
            TextureFactory(SDL_Renderer* renderer):
                _renderer(renderer)
            {}

            Texture Create(const ImageSource& source, bool cache) override
            {
                if(!cache)
                {
                    return source.CreateTexture(_renderer);
                }

                if(auto it = _textures.find(source); it != _textures.end())
                {
                    _order.splice(_order.begin(), _order, it->second.OrderIt);
                    return it->second.Texture;
                }

                constexpr size_t cacheSize = 100;
                auto texture = source.CreateTexture(_renderer);

                if(texture)
                {
                    if(_textures.size() >= cacheSize)
                    {
                        const auto& source = _order.back();
                        _textures.erase(source);
                        _order.pop_back();
                    }

                    auto [it, _] = _textures.emplace(source, CachedTexture(texture, {}));
                    auto orderIt = _order.insert(_order.begin(), it->first);
                    it->second.OrderIt = orderIt;
                }

                return texture;
            }
        private:
            struct CachedTexture
            {
                Texture Texture;
                std::list<ImageSource>::iterator OrderIt;
            };

            SDL_Renderer* _renderer;
            std::unordered_map<ImageSource, CachedTexture> _textures;
            std::list<ImageSource> _order;
        };

        struct WindowResumeHandler
        {
            std::coroutine_handle<> Handle;

            void operator()(Window& sender, EventArgs e) const
            {
                Handle.resume();
            }

            bool operator==(const WindowResumeHandler&) const = default;
        };

        constexpr auto DefaultTitle = "Window";
        constexpr auto DefaultWidth = 1280;
        constexpr auto DefaultHeight = 720;
        constexpr auto DefaultPosition = Point(SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        constexpr auto DefaultFlags = SDL_WINDOW_HIDDEN;
    }

    Window::Window():
        _sdlWindow(SDL_CreateWindow(DefaultTitle, DefaultWidth, DefaultHeight, DefaultFlags)),
        _renderer(SDL_CreateRenderer(_sdlWindow, nullptr)),
        _inputManager(*this),
        _textureFactory(new TextureFactory(_renderer))
    {
        if(_sdlWindow == nullptr)
        {
            throw Exception("Unable to create a window: {}", SDL_GetError());
        }

        if(_renderer == nullptr)
        {
            throw Exception("Unable to create a renderer: {}", SDL_GetError());
        }

        if(App == nullptr)
        {
            throw Exception("Cannot create a window without an application");
        }

        if(!SDL_SetRenderDrawBlendMode(_renderer, SDL_BLENDMODE_BLEND))
        {
            Logging::LogWarning("Enable to set blend mode: {}", SDL_GetError());
        }

        _id = SDL_GetWindowID(_sdlWindow);
        App->AddWindow(*this);
    }

    Window::~Window()
    {
        if(App == nullptr)
        {
            throw Exception("Appication does not exist");
        }

        App->DetachWindow(*this);
        App->RemoveWindow(*this);
        DestroyRenderer();
        SDL_DestroyWindow(_sdlWindow);
    }

    SDL_Window* Window::GetSDLWindow() const noexcept
    {
        return _sdlWindow;
    }

    SDL_Renderer* Window::GetRenderer() const
    {
        return _renderer;
    }

    SDL_WindowID Window::GetId() const noexcept
    {
        return _id;
    }

    void Window::SetWidth(uint32_t value) noexcept
    {
        SDL_SetWindowSize(_sdlWindow, value, GetHeight());
    }

    uint32_t Window::GetWidth() const noexcept
    {
        int width = 0;
        SDL_GetWindowSize(_sdlWindow, &width, nullptr);
        return width;
    }

    void Window::SetHeight(uint32_t value) noexcept
    {
        SDL_SetWindowSize(_sdlWindow, GetWidth(), value);
    }

    uint32_t Window::GetHeight() const noexcept
    {
        int height = 0;
        SDL_GetWindowSize(_sdlWindow, nullptr, &height);
        return height;
    }

    void Window::SetSize(Size size) noexcept
    {
        SDL_SetWindowSize(_sdlWindow, size.Width, size.Height);
    }

    Size Window::GetSize() const noexcept
    {
        int width = 0, height = 0;
        SDL_GetWindowSize(_sdlWindow, &width, &height);
        return Size(width, height);
    }

    void Window::SetMaxSize(Size size) noexcept
    {
        SDL_SetWindowMaximumSize(_sdlWindow, size.Width, size.Height);
    }

    Size Window::GetMaxSize() const noexcept
    {
        int width = 0, height = 0;
        SDL_GetWindowMaximumSize(_sdlWindow, &width, &height);
        return Size(width, height);
    }

    void Window::SetMinSize(Size size) noexcept
    {        
        SDL_SetWindowMinimumSize(_sdlWindow, size.Width, size.Height);
    }

    Size Window::GetMinSize() const noexcept
    {
        int width = 0, height = 0;
        SDL_GetWindowMinimumSize(_sdlWindow, &width, &height);
        return Size(width, height);
    }

    void Window::SetTitle(std::string_view value) noexcept
    {
        SDL_SetWindowTitle(_sdlWindow, value.data());
    }

    std::string_view Window::GetTitle() const noexcept
    {
        return SDL_GetWindowTitle(_sdlWindow);
    }

    void Window::SetPosition(Point value) noexcept
    {
        SDL_SetWindowPosition(_sdlWindow, value.x, value.y);
    }

    Point Window::GetPosition() const noexcept
    {
        Point position {};
        SDL_GetWindowPosition(_sdlWindow, &position.x, &position.y);
        return position;
    }

    void Window::SetDisplayMode(WindowDisplayMode displayMode)
    {
        switch(displayMode)
        {
            case WindowDisplayMode::Window: 
                SDL_SetWindowFullscreen(_sdlWindow, false);
                SDL_SetWindowBordered(_sdlWindow, true);
                break;

            case WindowDisplayMode::BorderlessWindow:
                SDL_SetWindowFullscreen(_sdlWindow, false);
                SDL_SetWindowBordered(_sdlWindow, false);
                break;

            case WindowDisplayMode::Fullscreen:
                SDL_SetWindowFullscreen(_sdlWindow, true);
                break;
        }
    }

    WindowDisplayMode Window::GetDisplayMode() const noexcept
    {
        auto flags = SDL_GetWindowFlags(_sdlWindow);
        auto state = SDL_WindowFlags(flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_BORDERLESS));

        switch(state)
        {
            case SDL_WINDOW_FULLSCREEN:
                return WindowDisplayMode::Fullscreen;

            case SDL_WINDOW_BORDERLESS:
                return WindowDisplayMode::BorderlessWindow;

            default:
                return WindowDisplayMode::Window;
        }
    }

    void Window::SetWindowState(WindowState state) noexcept
    {
        switch(state)
        {
            case WindowState::Normal: 
                SDL_RestoreWindow(_sdlWindow);
                break;

            case WindowState::Minimized:
                SDL_MinimizeWindow(_sdlWindow);
                break;

            case WindowState::Maximized:
                SDL_MaximizeWindow(_sdlWindow);
                break;
        }
    }

    WindowState Window::GetWindowState() const noexcept
    {
        auto flags = SDL_GetWindowFlags(_sdlWindow);
        auto state = SDL_WindowFlags(flags & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_MAXIMIZED));

        switch(state)
        {
            case SDL_WINDOW_MINIMIZED: 
                return WindowState::Minimized;

            case SDL_WINDOW_MAXIMIZED: 
                return WindowState::Maximized;

            default:
                return WindowState::Normal;
        }
    }

    void Window::SetIcon(Surface icon)
    {
        _icon = icon;

        if(!SDL_SetWindowIcon(_sdlWindow, _icon))
        {
            Logging::LogWarning("Unable to set a window icon: {}", SDL_GetError());
        }
    }

    Surface Window::GetIcon() const
    {
        return _icon;
    }
    
    void Window::SetResizable(bool value) noexcept
    {
        SDL_SetWindowResizable(_sdlWindow, value);
    }

    bool Window::IsResizable() const
    {
        return SDL_GetWindowFlags(_sdlWindow) & SDL_WINDOW_RESIZABLE;
    }

    void Window::SetAlwayOnTop(bool value)
    {
        SDL_SetWindowAlwaysOnTop(_sdlWindow, value);
    }

    bool Window::IsAlwayOnTop() const
    {
        return SDL_GetWindowFlags(_sdlWindow) & SDL_WINDOW_ALWAYS_ON_TOP;
    }

    void Window::SetOwner(Window* owner)
    {
        if(_owner == owner)
        {
            return;
        }

        if(_owner)
        {
            std::erase(_owner->_ownedWindows, Ref(this));
        }

        _owner = owner;

        if(owner != nullptr)
        {
            if(SDL_SetWindowParent(_sdlWindow, owner->_sdlWindow))
            {
                owner->_ownedWindows.emplace_back(this);
            }
            else
            {
                Logging::LogWarning("Unable to set an owner for a window: {}", SDL_GetError());
            }
        }
        else
        {
            SDL_SetWindowParent(_sdlWindow, nullptr);
        }
    }

    Window* Window::GetOwner() const
    {
        return _owner;
    }

    const std::list<Ref<Window>>& Window::GetOwnedWindows() const
    {
        return _ownedWindows;
    }

    void Window::SetContent(const Ref<UIElement>& value)
    {
        auto source = GetValueSource();

        if(_contentSource > source)
        {
            return;
        }

        if(_content == value)
        {
            _contentSource = source;
            return;
        }

        if(_content)
        {
            _content->SetParent(nullptr);

            if(IsAttachedToLogicalTree())
            {
                _content->OnDetachedFromLogicalTree();
            }
        }

        _content = value;
        _contentSource = source;
        
        if(_content)
        {
            _content->SetParent(this);

            if(IsAttachedToLogicalTree())
            {
                _content->OnAttachedToLogicalTree();
            }
        }

        OnPropertyChanged(ContentProperty);
    }

    Ref<UIElement> Window::HitTest(FPoint point) const
    {
        return _content ? _content->HitTest(point) : nullptr;
    }

    void Window::ApplyStyling()
    {
        ApplyStyle();
        
        if(_content)
        {
            _content->ApplyStyling();
        }
    }

    void Window::MarkDirty()
    {
        _isRenderValid = false;
    }

    ITextureFactory& Window::GetTextureFactory()
    {
        return *_textureFactory;
    }

    FocusManager& Window::GetFocusManager()
    {
        return _inputManager.GetFocusManager();
    }

    bool Window::NeedsRendering() const noexcept
    {
        return !_isRenderValid;
    }

    void Window::Show()
    {
        if(IsVisible())
        {
            return;
        }

        App->AttachWindow(*this);
        SDL_ShowWindow(_sdlWindow);
    }

    Window::ModalAwaiter Window::ShowModal(Window& owner)
    {
        if(IsVisible())
        {
            return ModalAwaiter(*this);
        }

        _isModal = true;

        SetOwner(&owner);

        if(!SDL_SetWindowModal(_sdlWindow, true))
        {
            Logging::LogWarning("Unable to set a modal window: {}", SDL_GetError());
        }

        SetPosition(DefaultPosition);
        Show();

        return ModalAwaiter(*this);
    }

    void Window::Hide()
    {
        SDL_HideWindow(_sdlWindow);
    }

    void Window::Close()
    {
        SDL_Event e;
        e.window =
        {
            .type = SDL_EVENT_WINDOW_CLOSE_REQUESTED,
            .windowID = _id
        };
        SDL_PushEvent(&e);
    }

    void Window::Activate()
    {
        SDL_RaiseWindow(_sdlWindow);
    }

    bool Window::IsActivated() const noexcept
    {
        return _isActivated;
    }

    bool Window::IsVisible() const
    {
        return !(SDL_GetWindowFlags(_sdlWindow) & SDL_WINDOW_HIDDEN);
    }

    bool Window::IsClosed() const noexcept
    {
        return _isClosed;
    }

    void Window::Render(RenderContext& context)
    {
        _backgroundFragment(context, {});

        if(_content)
        {
            _content->Render(context);
        }
    }

    void Window::Process()
    {
        if(_content)
        {
            if(_content->NeedsMeasure())
            {
                //Stopwatch sw = Stopwatch::StartNew();
                auto [width, height] = GetSize();
                _content->Measure(FSize(width, height));
                //Logging::LogInfo("Measure: {}", sw.Elapsed().ToString());
            }

            if(_content->NeedsArrange())
            {
                //Stopwatch sw = Stopwatch::StartNew();
                auto [width, height] = GetSize();
                _content->Arrange(FRect(0, 0, width, height));
                //Logging::LogInfo("Arrange: {}", sw.Elapsed().ToString());
            }
        }
    }

    void Window::OnPropertyChanged(PropertyBase& property)
    {
        Renderable::OnPropertyChanged(property);

        if(property == ContentProperty)
        {
            InvalidateRender();
        }
    }

    void Window::OnCursorChanged(Cursor cursor)
    {
        if(!_content || !_content->IsMouseOver())
        {
            SDL_SetCursor(cursor);
        }
    }

    void Window::OnBackgroundChanged(const Brush& background)
    {
        _backgroundFragment = std::visit(BackgroundVisitor(_textureFactory), background);
    }

    void Window::OnDataContextChanged(const Ref<ObservableObject>& dataContext)
    {
        if(_content)
        {
            ValueSourceScope scope(_content, ValueSource::Inheritance);
            _content->SetDataContext(dataContext);
        }
    }

    void Window::OnAttachedToLogicalTree()
    {
        Renderable::OnAttachedToLogicalTree();
        SetVisualRoot(this);
        ApplyBindings();
        
        if(_content)
        {
            _content->OnAttachedToLogicalTree();
        }
    }

    void Window::OnDetachedFromLogicalTree()
    {
        Renderable::OnDetachedFromLogicalTree();

        if(_content)
        {
            _content->OnDetachedFromLogicalTree();
        }
    }

    Ref<Style> Window::CreateDefaultStyle() const
    {
        return New<WindowStyle>();
    }

    void Window::OnWindowStateChanged(WindowStateChangedEventArgs e)
    {
        WindowStateChanged.Invoke(*this, e);
    }

    void Window::OnPositionChanged(WindowPositionChangedEventArgs e)
    {
        PositionChanged.Invoke(*this, e);
    }

    void Window::OnWindowSizeChanged(WindowSizeChangedEventArgs e)
    {
        InvalidateRender();

        if(_content)
        {
            _content->InvalidateMeasure();
        }

        SizeChanged.Invoke(*this, e);
    }

    void Window::OnKeyUp(KeyEventArgs& e)
    {
        _inputManager.HandleKeyUp(e);
    }

    void Window::OnKeyDown(KeyEventArgs& e)
    {
        _inputManager.HandleKeyDown(e);
    }

    void Window::OnMouseMove(MouseMoveEventArgs e)
    {
        _inputManager.HandleMouseMove(e);
    }

    void Window::OnMouseDown(MouseClickEventArgs& e)
    {
        _inputManager.HandleMouseDown(e);
    }

    void Window::OnMouseUp(MouseClickEventArgs& e)
    {
        _inputManager.HandleMouseUp(e);
    }

    void Window::OnMouseWheelChanged(MouseWheelEventArgs& e)
    {
        _inputManager.HandleMouseWheelChanged(e);
    }

    void Window::OnActivated()
    {
        _isActivated = true;

        if(_content && _content->IsMouseOver())
        {
            SDL_SetCursor(_content->GetCursor());
        }
        else
        {
            SDL_SetCursor(GetCursor());
        }
    }

    void Window::OnDeactivated()
    {
        _isActivated = false;
    }

    void Window::OnShown()
    {
        _isClosed = false;
    }

    void Window::OnClosing(CancelEventArgs& e)
    {   
        Closing.Invoke(*this, e);

        if(e.Cancel)
        {
            return;
        }

        _isClosing = true;
        App->DetachWindow(*this);              
    }

    void Window::OnClosed()
    {
        _isClosing = false;
        _isClosed = true;

        if(_isModal)
        {
            SDL_SetWindowModal(_sdlWindow, false);
            SetOwner(nullptr);
            _isModal = false;
        }

        Closed.Invoke(*this);
    }

    void Window::RenderCore()
    {
        if(NeedsRendering())
        {
            RenderContext context(_renderer);
            Render(context);
            SDL_RenderPresent(_renderer);
            _isRenderValid = true;
        }
    }

    void Window::DestroyRenderer()
    {
        delete _textureFactory;
        SDL_DestroyRenderer(_renderer);
    }

    Window::ModalAwaiter::ModalAwaiter(Window& window):
        _window(window)
    {}

    Window::ModalAwaiter::~ModalAwaiter()
    {
        if(_hasSuspended)
        {
            _window.Closed -= WindowResumeHandler(_handle);
        }
    }

    bool Window::ModalAwaiter::await_ready()
    {
        return !_window.IsClosed();
    }

    void Window::ModalAwaiter::await_suspend(std::coroutine_handle<> handle)
    {
        _hasSuspended = true;
        _handle = handle;
        _window.Closed += WindowResumeHandler(handle);
    }

    void WindowStyle::OnBase(StyleContext& context)
    {
        context.Set(Window::BackgroundProperty, Colors::White);
    }
}