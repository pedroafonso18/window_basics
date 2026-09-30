#ifndef WINDOW_BASICS_H
#define WINDOW_BASICS_H

#include <algorithm>
#include <string>
#include <vector>

#include <raylib.h>

struct WB_CoreConfiguration {
    int width;
    int height;
    bool resizable = false;
    std::string name = "Window";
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
    virtual void OnEachDraw() = 0;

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
        const WB_CoreConfiguration& config,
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
    void OnEachDraw();

    const WB_CoreConfiguration& m_config;
    std::vector<Layer*> m_layers;
};

#ifdef WINDOW_BASICS_IMPLEMENTATION

void Core::Begin()
{
    // TODO: Move raylib-specific implementation somewhere else.
    InitWindow(
        m_config.width,
        m_config.height,
        m_config.name.c_str()
    );

    if (m_config.resizable) {
        SetWindowFlag(FLAG_WINDOW_RESIZABLE);
    }

    Startup();

    while (!WindowShouldClose()) {
        Update();

        BeginDrawing();

        OnEachDraw();

        EndDrawing();
    }

    CloseWindow();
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

void Core::OnEachDraw()
{
    for (Layer* layer : m_layers) {
        layer->OnEachDraw();
    }
}

#endif // WINDOW_BASICS_IMPLEMENTATION

#endif // WINDOW_BASICS_H