#define WINDOW_BASICS_RAYLIB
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
            DrawRectangle(100, 100, 200, 100, RED);
        }
};

int main() {
    WB_CoreConfiguration config{800, 600, false, "My Window"};
    GameLayer base_layer;
    Core core(config, &base_layer);
    core.Begin();
}