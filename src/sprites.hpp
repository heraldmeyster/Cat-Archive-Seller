#pragma once
#include <SDL.h>
#include <cmath>
#include <cstdint>
#include "ui_retro.hpp"

namespace Sprites {

inline void drawGlow(SDL_Renderer* r, int cx, int cy,
                     int rad, SDL_Color col) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    for (int step = 4; step >= 1; --step) {
        int curR = (rad * step) / 4;
        uint8_t a = (uint8_t)(col.a / (step * 1.5f));
        UI::setCol(r, {col.r, col.g, col.b, a});
        for (int dy = -curR; dy <= curR; dy += 3) {
            int span = (int)std::sqrt((float)(curR * curR - dy * dy));
            SDL_RenderDrawLine(r, cx - span, cy + dy,
                               cx + span, cy + dy);
        }
    }
}

inline void drawStreetMap(SDL_Renderer* r, float timeSec) {
    // Тротуары (верх и низ)
    UI::fillRect(r, 0, 75, 1280, 175, {42, 32, 26, 255});
    UI::fillRect(r, 0, 560, 1280, 160, {42, 32, 26, 255});
    for (int x = 0; x < 1280; x += 32) {
        UI::fillRect(r, x, 75, 2, 175, {28, 20, 16, 255});
        UI::fillRect(r, x, 560, 2, 160, {28, 20, 16, 255});
    }
    // Бордюры
    UI::fillRect(r, 0, 246, 1280, 6, {180, 110, 30, 255});
    UI::fillRect(r, 0, 556, 1280, 6, {180, 110, 30, 255});

    // Дорога (2 полосы + разделитель как в GTA CTW)
    UI::fillRect(r, 0, 252, 1280, 136, {24, 24, 28, 255});
    UI::fillRect(r, 0, 388, 1280, 32, {34, 42, 26, 255});
    UI::fillRect(r, 0, 420, 1280, 136, {24, 24, 28, 255});

    // Прерывистая разметка
    for (int x = 20; x < 1280; x += 90) {
        UI::fillRect(r, x, 318, 44, 4, {150, 130, 90, 160});
        UI::fillRect(r, x, 486, 44, 4, {150, 130, 90, 160});
    }

    // Уличные фонари с длинными тенями и светом
    int poles[3] = {240, 640, 1040};
    for (int px : poles) {
        UI::fillRect(r, px - 6, 396, 55, 6, {8, 8, 10, 150});
        UI::fillRect(r, px, 355, 6, 46, {18, 18, 22, 255});
        UI::fillRect(r, px - 4, 350, 14, 8, {255, 102, 0, 255});
        float pulse = 1.0f + 0.05f * std::sin(timeSec * 4.0f + px);
        drawGlow(r, px + 3, 356, (int)(95 * pulse), {255, 102, 0, 85});
    }
}

inline void drawShopBuilding(SDL_Renderer* r, int x, int y,
                             const std::string& title,
                             bool robbed, bool active) {
    int bx = x - 95, by = y - 115, bw = 190, bh = 115;
    // Тень здания
    UI::fillRect(r, bx + 10, by + 12, bw, bh, {0, 0, 0, 130});
    // Стена и 2.5D крыша
    UI::fillRect(r, bx, by, bw, bh, {34, 28, 38, 255});
    UI::fillRect(r, bx + 6, by + 6, bw - 12, 62, {22, 18, 26, 255});
    SDL_Color neon = robbed ? UI::COL_DIM :
                     (active ? UI::COL_ORANGE : UI::COL_CYAN);
    UI::drawBox(r, bx, by, bw, bh, {0, 0, 0, 0}, neon);

    // Светящиеся витрины с манекенами
    SDL_Color winCol = robbed ? SDL_Color{25, 25, 30, 255}
                              : SDL_Color{255, 130, 30, 190};
    UI::fillRect(r, bx + 16, by + 76, 52, 28, winCol);
    UI::fillRect(r, bx + 122, by + 76, 52, 28, winCol);
    // Дверь по центру
    UI::fillRect(r, bx + 80, by + 74, 30, 41, {16, 14, 18, 255});

    // Неоновая вывеска на крыше
    UI::drawBox(r, bx + 14, by + 16, bw - 28, 34,
                {14, 12, 18, 245}, neon);
    UI::drawText(r, title, bx + 24, by + 26, 2, neon);
}

inline void drawCar(SDL_Renderer* r, float fx, float fy,
                    bool right, SDL_Color body) {
    int x = (int)fx, y = (int)fy;
    UI::fillRect(r, x + 6, y + 8, 96, 46, {0, 0, 0, 140});
    UI::fillRect(r, x, y, 96, 44, body);
    // Крыша и лобовое стекло (вид сверху как в GTA CTW)
    UI::fillRect(r, x + 20, y + 5, 52, 34,
                 {(uint8_t)(body.r + 25), (uint8_t)(body.g + 25),
                  (uint8_t)(body.b + 25), 255});
    int glassX = right ? (x + 62) : (x + 16);
    UI::fillRect(r, glassX, y + 7, 14, 30, {25, 35, 48, 255});
    // Свет фар
    int lightX = right ? (x + 115) : (x - 20);
    drawGlow(r, lightX, y + 22, 36, {255, 200, 110, 95});
}

inline SDL_Color mapPixel(char ch) {
    switch (ch) {
        case 'B': return {16, 16, 20, 255};
        case 'H': return {58, 36, 24, 255};
        case 'R': return {255, 102, 0, 255};
        case 'C': return {40, 44, 54, 255};
        case 'L': return {80, 85, 100, 255};
        case 'S': return {215, 178, 142, 255};
        case 'G': return {140, 145, 160, 255};
        case 'W': return {240, 240, 245, 255};
        case 'D': return {110, 24, 28, 255};
        case 'P': return {32, 58, 110, 255};
        default:  return {0, 0, 0, 0};
    }
}

inline void drawChar(SDL_Renderer* r, const char* art[16],
                     int x, int y, int sc, bool flip, int sway) {
    UI::fillRect(r, x + 2 * sc, y + 14 * sc,
                 12 * sc, 3 * sc, {0, 0, 0, 130});
    for (int row = 0; row < 16; ++row) {
        int sh = (row >= 8 && row <= 13) ? sway : 0;
        for (int col = 0; col < 16; ++col) {
            char ch = art[row][flip ? (15 - col) : col];
            if (ch == '.') continue;
            UI::fillRect(r, x + (col + sh) * sc,
                         y + row * sc, sc, sc, mapPixel(ch));
        }
    }
}

inline void drawCat(SDL_Renderer* r, int x, int y,
                    int sc, bool flip, float t, bool mov) {
    static const char* art[16] = {
        "....HHHHHH......",
        "..HHHHHHHHHH....",
        "...B.BBBB.B.....",
        "...BRBBBBRB.....",
        "....BBBBBB......",
        "...LCCCCCCL.....",
        "..LCCCCCCCCL....",
        "..CCCCCCCCCC....",
        "..CCCCCCCCCC....",
        ".CCCCCCCCCCCC...",
        ".CCCCCCCCCCCC...",
        ".CCCCCCCCCCCC...",
        "..CC..CC..CC....",
        "..CC..CC..CC....",
        "...BB....BB.....",
        "...BB....BB....."
    };
    int sway = mov ? (int)(std::sin(t * 15.0f) * 1.5f) : 0;
    drawChar(r, art, x, y, sc, flip, sway);
}

inline void drawDon(SDL_Renderer* r, int x, int y, int sc, float t) {
    static const char* art[16] = {
        "...HHHHHHHH.....",
        ".HHHHHHHHHHHH...",
        "...SSSSSSSS.....",
        "...SBSSSSBS.....",
        "...SSSSSSSS.....",
        "....SSRR........",
        "..DDDDDDDDDD....",
        ".DDDDWWWWDDDD...",
        ".DDDDWWWWDDDD...",
        ".DDDDDDDDDDDD...",
        "..DDDDDDDDDD....",
        "...BB....BB.....",
        "...BB....BB.....",
        "..HHH....HHH....",
        "..HHH....HHH....",
        "................"
    };
    drawChar(r, art, x, y, sc, false, 0);
    int sy = y + 4 * sc - (int)std::fmod(t * 16.0f, 14.0f);
    UI::fillRect(r, x + 7 * sc, sy, sc, sc, {200, 200, 210, 150});
}

inline void drawSilas(SDL_Renderer* r, int x, int y, int sc) {
    static const char* art[16] = {
        "....WWWWWW......",
        "...WWWWWWWW.....",
        "...GGGGGGGG.....",
        "...GRG..GRG.....",
        "....SSSSSS......",
        "...CCCCCCCC.....",
        "..CCCCCCCCCC....",
        "..CCCCCCCCCC....",
        "..CCCCCCCCCC....",
        "...CCCCCCCC.....",
        "...CC....CC.....",
        "...CC....CC.....",
        "...BB....BB.....",
        "..WWW....WWW....",
        "..WWW....WWW....",
        "................"
    };
    drawChar(r, art, x, y, sc, false, 0);
}

inline void drawCop(SDL_Renderer* r, int x, int y, int sc, bool right) {
    static const char* art[16] = {
        "....PPPPPP......",
        "...PPPPPPPP.....",
        "....SSSSSS......",
        "...SBSSSSBS.....",
        "....SSSSSS......",
        "..PPPPPPPPPP....",
        ".PPPPPRPPPPPP...",
        ".PPPPPPPPPPPP...",
        "..PPPPPPPPPP....",
        "...PP....PP.....",
        "...PP....PP.....",
        "...BB....BB.....",
        "..BBB....BBB....",
        "................",
        "................",
        "................"
    };
    int lx = right ? (x + 70) : (x - 40);
    drawGlow(r, lx, y + 25, 48, {255, 220, 130, 80});
    drawChar(r, art, x, y, sc, !right, 0);
}

} // namespace Sprites
