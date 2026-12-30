#pragma once
#include <SDL.h>
#include <cmath>
#include "ui_retro.hpp"

namespace Sprites {

inline SDL_Color mapPixel(char ch) {
    switch (ch) {
        case 'B': return {18, 18, 22, 255};     // Черный мех
        case 'H': return {52, 34, 24, 255};     // Шляпа
        case 'R': return {255, 102, 0, 255};    // Оранжевый неон
        case 'C': return {38, 40, 48, 255};     // Пальто UNDERPAW
        case 'L': return {70, 74, 86, 255};     // Отвороты плаща
        case 'S': return {210, 175, 140, 255};  // Кожа/морда
        case 'G': return {140, 140, 150, 255};  // Металл/очки
        case 'W': return {235, 235, 235, 255};  // Белый акцент
        case 'D': return {95, 25, 25, 255};     // Пиджак Дона
        default:  return {0, 0, 0, 0};
    }
}

inline void drawCat(SDL_Renderer* r, int x, int y,
                    int sc, bool flip, float timeSec,
                    bool moving) {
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

    int sway = moving ? (int)(std::sin(timeSec * 14.0f) * 1.5f) : 0;

    // Тень под котом
    UI::fillRect(r, x + 2 * sc, y + 14 * sc,
                 12 * sc, 3 * sc, {0, 0, 0, 110});

    for (int row = 0; row < 16; ++row) {
        int rowShift = (row >= 9 && row <= 13) ? sway : 0;
        for (int col = 0; col < 16; ++col) {
            int srcCol = flip ? (15 - col) : col;
            char ch = art[row][srcCol];
            if (ch == '.') continue;
            SDL_Color c = mapPixel(ch);
            UI::fillRect(r, x + (col + rowShift) * sc,
                         y + row * sc, sc, sc, c);
        }
    }
}

inline void drawDonCord(SDL_Renderer* r, int x, int y,
                        int sc, float timeSec) {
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
        ".DDDDDDDDDDDD...",
        "..DDDDDDDDDD....",
        "...BB....BB.....",
        "...BB....BB.....",
        "..HHH....HHH....",
        "..HHH....HHH...."
    };

    UI::fillRect(r, x + 2 * sc, y + 14 * sc,
                 12 * sc, 3 * sc, {0, 0, 0, 120});

    for (int row = 0; row < 16; ++row) {
        for (int col = 0; col < 16; ++col) {
            char ch = art[row][col];
            if (ch == '.') continue;
            UI::fillRect(r, x + col * sc, y + row * sc,
                         sc, sc, mapPixel(ch));
        }
    }

    // Дым от сигары
    int smokeY = y + 4 * sc - (int)(std::fmod(timeSec * 15.0f, 12.0f));
    UI::fillRect(r, x + 7 * sc, smokeY, sc, sc, {180, 180, 190, 140});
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
        "..CCCCCCCCCC....",
        "...CCCCCCCC.....",
        "...CC....CC.....",
        "...CC....CC.....",
        "...BB....BB.....",
        "..WWW....WWW....",
        "..WWW....WWW...."
    };

    for (int row = 0; row < 16; ++row) {
        for (int col = 0; col < 16; ++col) {
            char ch = art[row][col];
            if (ch == '.') continue;
            UI::fillRect(r, x + col * sc, y + row * sc,
                         sc, sc, mapPixel(ch));
        }
    }
}

inline void drawTile(SDL_Renderer* r, int type, int x, int y, int sz) {
    if (type == 0) {
        // Ночная пыльная дорога Stitch Creek
        UI::fillRect(r, x, y, sz, sz, {24, 20, 22, 255});
        if (((x + y) / sz) % 3 == 0) {
            UI::fillRect(r, x + 8, y + 12, 4, 4, {34, 28, 30, 255});
        }
    } else if (type == 1) {
        // Деревянный тротуар
        UI::fillRect(r, x, y, sz, sz, {52, 36, 26, 255});
        UI::fillRect(r, x, y + sz - 2, sz, 2, {32, 20, 14, 255});
    } else if (type == 2) {
        // Стена секонд-хенда
        UI::fillRect(r, x, y, sz, sz, {32, 28, 36, 255});
        UI::fillRect(r, x, y, sz, 3, {255, 102, 0, 180});
    } else if (type == 3) {
        // Пол внутри магазина
        UI::fillRect(r, x, y, sz, sz, {38, 30, 32, 255});
        UI::fillRect(r, x + 2, y + 2, sz - 4, sz - 4, {44, 35, 38, 255});
    }
}

} // namespace Sprites
