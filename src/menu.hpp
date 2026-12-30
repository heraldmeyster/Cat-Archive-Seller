#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include "ui_retro.hpp"
#include "sprites.hpp"

namespace Menu {

inline void drawMainOrPause(SDL_Renderer* r, bool isPause,
                            int selIdx, bool showHelp,
                            float timeSec) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    UI::fillRect(r, 0, 0, 1280, 720, {8, 6, 12, isPause ? 200 : 165});

    UI::drawBox(r, 340, 110, 600, 490, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "CR: CAT ARCHIVE SELLER",
                 380, 140, 3, UI::COL_ORANGE);
    UI::drawText(r, isPause ? "// ПАУЗА В СТИЧ-КРИК"
                            : "// НОЧНОЙ ВЕСТЕРН-АРХИВ",
                 380, 178, 2, UI::COL_CYAN);

    Sprites::drawCat(r, 835, 130, 3, true, timeSec, true);

    if (showHelp) {
        UI::drawBox(r, 370, 225, 540, 270, {22, 18, 28, 255}, UI::COL_CYAN);
        UI::drawText(r, "УПРАВЛЕНИЕ:", 395, 245, 2, UI::COL_ORANGE);
        UI::drawText(r, "WASD / СТРЕЛКИ - ХОДЬБА", 395, 280, 2, UI::COL_WHITE);
        UI::drawText(r, "SHIFT - РЫВОК В ПАЛЬТО", 395, 310, 2, UI::COL_WHITE);
        UI::drawText(r, "E - ВЗЛОМ ДВЕРИ / СЕЙФА", 395, 340, 2, UI::COL_WHITE);
        UI::drawText(r, "ЛКМ / ПРОБЕЛ - ОГОНЬ", 395, 370, 2, UI::COL_WHITE);
        UI::drawText(r, "TAB - АРХИВНЫЙ ГАРДЕРОБ", 395, 400, 2, UI::COL_WHITE);
        UI::drawText(r, "[ESC / ENTER - НАЗАД]", 395, 450, 2, UI::COL_GREEN);
        return;
    }

    std::vector<std::string> items;
    if (isPause) {
        items = {"ПРОДОЛЖИТЬ РЕЙД", "НОВАЯ ИГРА", "УПРАВЛЕНИЕ", "ВЫХОД"};
    } else {
        items = {"НАЧАТЬ РЕЙД", "УПРАВЛЕНИЕ", "ВЫХОД НА РАБОЧИЙ СТОЛ"};
    }

    for (int i = 0; i < (int)items.size(); ++i) {
        int by = 235 + i * 74;
        bool act = (i == selIdx);
        SDL_Color bg = act ? SDL_Color{55, 28, 12, 255}
                           : SDL_Color{22, 18, 28, 255};
        SDL_Color br = act ? UI::COL_ORANGE : UI::COL_DIM;
        UI::drawBox(r, 380, by, 520, 56, bg, br);
        std::string label = (act ? "> " : "  ") + items[i];
        UI::drawText(r, label, 405, by + 19, 2,
                     act ? UI::COL_WHITE : UI::COL_CYAN);
    }

    UI::drawText(r, "W/S - ВЫБОР   ENTER - ОК   ESC - НАЗАД",
                 385, 555, 2, UI::COL_DIM);
    UI::drawText(r, "BY CAESAR REVERSE // @RECAESARVERSE",
                 425, 695, 2, {255, 102, 0, 150});
}

} // namespace Menu
