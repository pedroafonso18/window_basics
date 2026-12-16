# Window Basics

Biblioteca C++ de cabeçalho único para gerenciar uma janela Raylib ou SDL2 com sistema de layers.

Single-header C++ library for managing a Raylib or SDL2 window with a layer system.

## Uso / Usage

Inclua `windowBasics.h`, selecione exatamente um backend (`WINDOW_BASICS_RAYLIB` ou `WINDOW_BASICS_SDL2`) e defina `WINDOW_BASICS_IMPLEMENTATION` antes da inclusão em exatamente um arquivo `.cpp`. Nos demais arquivos, inclua o header normalmente e defina o mesmo backend.

Include `windowBasics.h`, select exactly one backend (`WINDOW_BASICS_RAYLIB` or `WINDOW_BASICS_SDL2`), and define `WINDOW_BASICS_IMPLEMENTATION` before including it in exactly one `.cpp` file. In other files, include the header normally and define the same backend.

```cpp
// main.cpp
#define WINDOW_BASICS_SDL2
// Use WINDOW_BASICS_RAYLIB instead to select Raylib.
#define WINDOW_BASICS_IMPLEMENTATION
#include "windowBasics.h"

class GameLayer : public Layer {
public:
    GameLayer() : Layer(0) {}

    void OnUpdate() override {}
    void OnStartup() override {}

    void OnEachDraw(RenderContext& context) override
    {
#ifdef WINDOW_BASICS_SDL2
        SDL_Renderer* renderer = context.GetRenderer();
        SDL_SetRenderDrawColor(renderer, 220, 60, 60, 255);
        SDL_Rect rectangle{100, 100, 200, 100};
        SDL_RenderFillRect(renderer, &rectangle);
#elif defined(WINDOW_BASICS_RAYLIB)
        DrawRectangle(100, 100, 200, 100, RED);
#endif
    }
};

int main()
{
    WB_CoreConfiguration config{800, 600, false, "My Window"};
    GameLayer base_layer;
    Core core(config, &base_layer);
    core.Begin();
}
```

In other source files, select the same backend but do not define `WINDOW_BASICS_IMPLEMENTATION`:

```cpp
#define WINDOW_BASICS_SDL2
#include "windowBasics.h"
```

Link the application against the selected backend: Raylib for `WINDOW_BASICS_RAYLIB`, or SDL2 for `WINDOW_BASICS_SDL2`. With SDL2, `RenderContext::GetRenderer()` provides the `SDL_Renderer*` used to draw in `OnEachDraw`.
