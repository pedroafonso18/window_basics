#define WINDOW_BASICS_SDL2
#define WINDOW_BASICS_IMPLEMENTATION

#include "../windowBasics.h"

class GameLayer : public Layer {
    public:
        GameLayer() : Layer(0) {}

        void OnUpdate() override {}
        void OnStartup() override {}

        void OnEachDraw(
            RenderContext& context
        ) override
        {
            SDL_Renderer* renderer = context.GetRenderer();
            SDL_SetRenderDrawColor(renderer, 220, 60, 60, 255);
            SDL_Rect rectangle{100, 100, 200, 100};
            SDL_RenderFillRect(renderer, &rectangle);
        }
};

int main() {
    WB_CoreConfiguration config{800, 600, false, "My Window"};
    GameLayer base_layer;
    Core core(config, &base_layer);
    core.Begin();
}