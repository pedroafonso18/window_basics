#ifndef WINDOW_BASICS_H
#define WINDOW_BASICS_H

#include <algorithm>
#include <string>
#include <vector>

#ifdef WINDOW_BASICS_RAYLIB
    #include <raylib.h>
#elif defined(WINDOW_BASICS_SDL2)
    #include <SDL2/SDL.h>
#endif

struct WB_CoreConfiguration {
    int width;
    int height;
    bool resizable = false;
    std::string name = "Window";
};

class RenderContext {
    public:
        #ifdef WINDOW_BASICS_RAYLIB
            // Raylib doesn't require an explicit renderer.
        #elif defined(WINDOW_BASICS_SDL2)
            explicit RenderContext(SDL_Renderer* renderer)
                : m_renderer(renderer)
            {}

            SDL_Renderer* GetRenderer() const {
                return m_renderer;
            }

            private:
                SDL_Renderer* m_renderer;
    #endif
};

class Layer {
public:
    explicit Layer(
        const int id
    )
        : m_id(id)
    {}

    virtual ~Layer() = default;

    virtual void OnUpdate() = 0;
    virtual void OnStartup() = 0;
    virtual void OnEachDraw(RenderContext& context) = 0;

    int GetId() const
    {
        return m_id;
    }

private:
    const int m_id;
};

class Core {
public:
    Core(
        const WB_CoreConfiguration config,
        Layer* base_layer
    )
        : m_config(config)
    {
        m_layers.push_back(base_layer);
    }

    void AddLayer(
        Layer* new_layer
    )
    {
        m_layers.push_back(new_layer);
    }

    void PopLayer(
        const int layer_id
    )
    {
        auto it = std::find_if(
            m_layers.begin(),
            m_layers.end(),
            [layer_id](const auto* layer) {
                return layer->GetId() == layer_id;
            }
        );

        if (it != m_layers.end()) {
            m_layers.erase(it);
        }
    }

    void Begin();

private:
    void Startup();
    void Update();
    void OnEachDraw(RenderContext& context);

    const WB_CoreConfiguration m_config;
    std::vector<Layer*> m_layers;
};

#ifdef WINDOW_BASICS_IMPLEMENTATION

void Core::Begin()
{
    #ifdef WINDOW_BASICS_RAYLIB
        InitWindow(
            m_config.width,
            m_config.height,
            m_config.name.c_str()
        );

        if (m_config.resizable) {
            SetWindowState(FLAG_WINDOW_RESIZABLE);
        }

        Startup();

        RenderContext context;

        while (!WindowShouldClose()) {
            Update();

            BeginDrawing();

            OnEachDraw(context);

            EndDrawing();
        }

        CloseWindow();
    #elif defined(WINDOW_BASICS_SDL2)
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            return;
        }

        Uint32 window_flags = SDL_WINDOW_SHOWN;

        if (m_config.resizable) {
            window_flags |= SDL_WINDOW_RESIZABLE;
        }

        SDL_Window* window = SDL_CreateWindow(
            m_config.name.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            m_config.width,
            m_config.height,
            window_flags
        );

        if (!window) {
            SDL_Quit();
            return;
        }

        SDL_Renderer* renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_ACCELERATED
        );

        if (!renderer) {
            SDL_DestroyWindow(window);
            SDL_Quit();
            return;
        }

        RenderContext context(renderer);

        bool running = true;
        SDL_Event event;

        Startup();

        while (running) {
            while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                }
            }

            Update();

            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
            SDL_RenderClear(renderer);

            OnEachDraw(context);

            SDL_RenderPresent(renderer);
        }

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();

    #endif
}

void Core::Startup()
{
    for (Layer* layer : m_layers) {
        layer->OnStartup();
    }
}

void Core::Update()
{
    for (Layer* layer : m_layers) {
        layer->OnUpdate();
    }
}

void Core::OnEachDraw(RenderContext& context)
{
    for (Layer* layer : m_layers) {
        layer->OnEachDraw(context);
    }
}

#endif // WINDOW_BASICS_IMPLEMENTATION

#endif // WINDOW_BASICS_H