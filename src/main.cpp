#include <SDL.h>
#include <ctime>
#include <cstdlib>
#include "game.hpp"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    std::srand((unsigned)std::time(nullptr));

    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;

    SDL_Window* win = SDL_CreateWindow(
        "CR: Cat Archive Seller",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_SHOWN
    );
    if (!win) return 1;

    SDL_Renderer* ren = SDL_CreateRenderer(
        win, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!ren) return 1;

    Game game;
    Uint32 lastTick = SDL_GetTicks();

    while (!game.d.quitReq) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) game.d.quitReq = true;
            if (e.type == SDL_MOUSEMOTION) {
                game.d.mouseX = e.motion.x;
                game.d.mouseY = e.motion.y;
            }
            if (e.type == SDL_MOUSEBUTTONDOWN &&
                e.button.button == SDL_BUTTON_LEFT) {
                game.shootAt(e.button.x, e.button.y);
            }
            if (e.type == SDL_KEYDOWN && !e.key.repeat) {
                game.onKey(e.key.keysym.sym);
            }
        }

        Uint32 now = SDL_GetTicks();
        float dt = (now - lastTick) / 1000.0f;
        if (dt > 0.05f) dt = 0.05f;
        lastTick = now;

        const Uint8* keys = SDL_GetKeyboardState(nullptr);
        game.update(dt, keys);
        game.render(ren);
        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}

