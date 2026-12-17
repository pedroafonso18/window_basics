# Window Basics

Biblioteca C++ de cabeçalho único para gerenciar uma janela Raylib ou SDL2 com sistema de layers.

Single-header C++ library for managing a Raylib or SDL2 window with a layer system.

## Uso / Usage

Inclua `windowBasics.h`, selecione exatamente um backend (`WINDOW_BASICS_RAYLIB` ou `WINDOW_BASICS_SDL2`) e defina `WINDOW_BASICS_IMPLEMENTATION` antes da inclusão em exatamente um arquivo `.cpp`. Nos demais arquivos, inclua o header normalmente e selecione o mesmo backend.

Include `windowBasics.h`, select exactly one backend (`WINDOW_BASICS_RAYLIB` or `WINDOW_BASICS_SDL2`), and define `WINDOW_BASICS_IMPLEMENTATION` before including it in exactly one `.cpp` file. In other files, include the header normally and select the same backend.

Os exemplos completos estão em [`examples/`](examples/).

The complete examples are in [`examples/`](examples/).

## Compilar os exemplos / Build the examples

Instale o compilador C++ e a biblioteca de desenvolvimento do backend desejado. Os comandos abaixo também precisam do `pkg-config` e gravam os executáveis na raiz do projeto.

Install a C++ compiler and the development files for the backend you want to use. The commands below also require `pkg-config` and write the executables to the project root.

**Raylib**

```sh
g++ -std=c++17 examples/raylib.cpp -o raylib_example $(pkg-config --cflags --libs raylib) -lX11
./raylib_example
```

No Linux, `-lX11` é necessário quando a Raylib foi instalada como biblioteca estática e o arquivo `raylib.pc` não declara essa dependência.

On Linux, `-lX11` is needed when Raylib was installed as a static library and its `raylib.pc` file does not declare this dependency.

**SDL2**

```sh
g++ -std=c++17 examples/sdl.cpp -o sdl_example $(pkg-config --cflags --libs sdl2)
./sdl_example
```

Link your application against the selected backend: Raylib for `WINDOW_BASICS_RAYLIB`, or SDL2 for `WINDOW_BASICS_SDL2`. With SDL2, `RenderContext::GetRenderer()` provides the `SDL_Renderer*` used to draw in `OnEachDraw`.
