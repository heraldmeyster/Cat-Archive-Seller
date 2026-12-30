#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include <cmath>
#include "ui_retro.hpp"
#include "sprites.hpp"
#include "menu.hpp"

enum class State {
    TITLE, DIALOG, STREET, INTERIOR, LOCKPICK, SAFE, BOSS
};

struct Bullet { float x, y, vx, vy; bool fromPlayer; };
struct Car { float x, y, spd; SDL_Color col; };
struct Shop {
    std::string name, loot, bossName;
    int x, y;
    bool robbed;
};

struct GameData {
    State st = State::TITLE;
    int act = 1, hp = 100, cash = 0, wanted = 0, curShop = -1;
    float px = 140, py = 490, timeSec = 0, dashCd = 0;
    int mouseX = 640, mouseY = 360;
    bool flip = false, moving = false, showWardrobe = false;
    bool paused = false, menuHelp = false, quitReq = false;
    int menuIdx = 0;
    bool hasCoat = false, hasBoots = false;

    float copX = 700, copDir = 1.0f;
    std::vector<Car> cars;
    std::vector<Shop> shops;
    std::vector<std::string> dlgLines;
    int dlgIdx = 0;
    State nextAfterDlg = State::STREET;

    float lpCursor = 0.0f, lpDir = 1.7f;
    std::string safeSecret = "7391", safeInput = "", safeHint = "";

    std::string bossName = "ОХРАННИК";
    float bx = 960, by = 360, bTimer = 0;
    int bossHp = 150, bossMaxHp = 150;
    std::vector<Bullet> bullets;
};

inline void drawRadar(SDL_Renderer* r, const GameData& g) {
    int cx = 82, cy = 625, rad = 58;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    for (int dy = -rad; dy <= rad; ++dy) {
        int span = (int)std::sqrt((float)(rad * rad - dy * dy));
        UI::setCol(r, {18, 22, 28, 230});
        SDL_RenderDrawLine(r, cx - span, cy + dy, cx + span, cy + dy);
    }
    UI::fillRect(r, cx - 46, cy - 8, 92, 16, {55, 58, 65, 255});
    for (size_t i = 0; i < g.shops.size(); ++i) {
        int sx = cx - 42 + (int)((g.shops[i].x / 1280.0f) * 84);
        SDL_Color sc = g.shops[i].robbed ? UI::COL_DIM : UI::COL_GREEN;
        UI::fillRect(r, sx, cy - 24, 10, 10, sc);
    }
    int rx = cx - 45 + (int)((g.px / 1280.0f) * 90);
    int ry = cy - 35 + (int)((g.py / 720.0f) * 70);
    UI::fillRect(r, rx - 3, ry - 3, 6, 6, UI::COL_ORANGE);

    UI::setCol(r, UI::COL_CYAN);
    for (int a = 0; a < 360; a += 3) {
        float ang = a * 3.14159f / 180.0f;
        SDL_RenderDrawPoint(r, cx + (int)(std::cos(ang) * rad),
                            cy + (int)(std::sin(ang) * rad));
    }
    UI::drawBox(r, cx - 10, cy - rad - 8, 20, 18,
                UI::COL_BG, UI::COL_WHITE);
    UI::drawText(r, "N", cx - 5, cy - rad - 5, 2, UI::COL_WHITE);
}

inline void drawCtwHud(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 1015, 4, 249, 16, {255, 102, 0, 50});
    UI::drawText(r, "01000011 CAESAR // 02:40",
                 1022, 8, 1, UI::COL_ORANGE);

    UI::drawBox(r, 16, 22, 330, 54, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "АКТ " + std::to_string(g.act) + " // [ESC] МЕНЮ",
                 28, 30, 2, UI::COL_ORANGE);
    UI::drawText(r, "[TAB] ГАРДЕРОБ  [ЛКМ] ОГОНЬ",
                 28, 52, 2, UI::COL_CYAN);

    UI::drawBox(r, 930, 22, 334, 72, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "$" + std::to_string(g.cash),
                 946, 30, 3, UI::COL_GREEN);

    int hearts = (g.hp + 19) / 20;
    for (int i = 0; i < 5; ++i) {
        SDL_Color hc = (i < hearts) ? UI::COL_RED : UI::COL_DIM;
        UI::fillRect(r, 946 + i * 24, 62, 18, 16, hc);
    }
    for (int i = 0; i < 3; ++i) {
        SDL_Color sc = (i < g.wanted) ? UI::COL_ORANGE : UI::COL_DIM;
        UI::drawText(r, "*", 1080 + i * 18, 32, 2, sc);
    }
    UI::drawBox(r, 1155, 30, 96, 54, {15, 25, 18, 255}, UI::COL_GREEN);
    UI::drawText(r, "КЛИНКИ", 1167, 50, 2, UI::COL_GREEN);

    drawRadar(r, g);
    UI::drawText(r, "BY CAESAR REVERSE // @RECAESARVERSE",
                 160, 698, 2, {255, 102, 0, 145});
}

inline void drawWardrobeMenu(SDL_Renderer* r, const GameData& g) {
    UI::drawBox(r, 310, 140, 660, 430, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "АРХИВНЫЙ ГАРДЕРОБ КОТА [TAB - ЗАКРЫТЬ]",
                 345, 165, 2, UI::COL_ORANGE);

    UI::drawBox(r, 340, 210, 600, 75, {24, 22, 30, 255},
                g.hasCoat ? UI::COL_GREEN : UI::COL_DIM);
    UI::drawText(r, g.hasCoat ? "1. ПЛАЩ UNDERPAW (+СКОРОСТЬ БЕГА)"
                              : "1. [ЗАБЛОКИРОВАНО - СТАРЫЙ БАРХАТ]",
                 360, 238, 2, g.hasCoat ? UI::COL_WHITE : UI::COL_DIM);

    UI::drawBox(r, 340, 300, 600, 75, {24, 22, 30, 255},
                g.hasBoots ? UI::COL_GREEN : UI::COL_DIM);
    UI::drawText(r, g.hasBoots ? "2. САПОГИ 0-23 TABI (-40% УРОНА)"
                               : "2. [ЗАБЛОКИРОВАНО - ТЁМНЫЙ АРХИВ]",
                 360, 328, 2, g.hasBoots ? UI::COL_WHITE : UI::COL_DIM);

    UI::drawBox(r, 340, 390, 600, 75, {24, 22, 30, 255}, UI::COL_CYAN);
    UI::drawText(r, "НАЖМИ [H] ЧТОБЫ ВОССТАНОВИТЬ HP ЗА $200",
                 360, 418, 2, UI::COL_CYAN);
}

inline void renderScene(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 0, 0, 1280, 720, UI::COL_BG);

    if (g.st == State::TITLE) {
        Sprites::drawStreetMap(r, g.timeSec);
        for (size_t i = 0; i < g.shops.size(); ++i) {
            Sprites::drawShopBuilding(r, g.shops[i].x, g.shops[i].y,
                                      g.shops[i].name, false, i == 0,
                                      g.timeSec);
        }
        for (const auto& c : g.cars)
            Sprites::drawCar(r, c.x, c.y, c.spd > 0, c.col);
        Menu::drawMainOrPause(r, false, g.menuIdx, g.menuHelp, g.timeSec);
        return;
    }

    if (g.st == State::INTERIOR || g.st == State::BOSS) {
        UI::fillRect(r, 120, 110, 1040, 560, {34, 28, 34, 255});
        UI::drawBox(r, 120, 110, 1040, 560, {0,0,0,0}, UI::COL_ORANGE);
        for (int rx = 200; rx <= 560; rx += 180) {
            UI::drawBox(r, rx, 160, 120, 40, {55, 40, 45, 255}, UI::COL_DIM);
            UI::drawText(r, "ВЕШАЛКА", rx + 16, 172, 2, UI::COL_WHITE);
        }
        UI::drawBox(r, 960, 170, 110, 110, {22, 24, 30, 255}, UI::COL_GREEN);
        UI::drawText(r, "СЕЙФ [E]", 970, 215, 2, UI::COL_GREEN);
    } else {
        Sprites::drawStreetMap(r, g.timeSec);
        for (size_t i = 0; i < g.shops.size(); ++i) {
            bool actShop = ((int)i == g.act - 1);
            Sprites::drawShopBuilding(r, g.shops[i].x, g.shops[i].y,
                                      g.shops[i].name, g.shops[i].robbed,
                                      actShop, g.timeSec);
        }
        for (const auto& c : g.cars)
            Sprites::drawCar(r, c.x, c.y, c.spd > 0, c.col);

        Sprites::drawCop(r, (int)g.copX, 480, 3, g.copDir > 0);
        if (g.act == 1)
            Sprites::drawDon(r, 380, 200, 3, g.timeSec);
    }

    if (g.act == 3)
        Sprites::drawSilas(r, (int)g.px - 48, (int)g.py + 8, 3);
    Sprites::drawCat(r, (int)g.px, (int)g.py, 3,
                     g.flip, g.timeSec, g.moving);

    if (g.st == State::BOSS) {
        UI::setCol(r, {255, 102, 0, 120});
        SDL_RenderDrawLine(r, (int)g.px + 30, (int)g.py + 30,
                           g.mouseX, g.mouseY);
        UI::drawBox(r, g.mouseX - 8, g.mouseY - 8, 16, 16,
                    {0,0,0,0}, UI::COL_ORANGE);

        if (g.act == 3)
            Sprites::drawDon(r, (int)g.bx, (int)g.by, 4, g.timeSec);
        else
            Sprites::drawCop(r, (int)g.bx, (int)g.by, 4, false);

        for (const auto& b : g.bullets) {
            SDL_Color bc = b.fromPlayer ? UI::COL_ORANGE : UI::COL_RED;
            UI::fillRect(r, (int)b.x, (int)b.y, 12, 6, bc);
        }
        UI::drawBox(r, 400, 102, 480, 32, UI::COL_PANEL, UI::COL_RED);
        int bw = (472 * g.bossHp) / g.bossMaxHp;
        UI::fillRect(r, 404, 106, bw, 24, UI::COL_RED);
        UI::drawText(r, g.bossName, 415, 110, 2, UI::COL_WHITE);
    }

    drawCtwHud(r, g);

    if (g.paused) {
        Menu::drawMainOrPause(r, true, g.menuIdx, g.menuHelp, g.timeSec);
    } else if (g.showWardrobe) {
        drawWardrobeMenu(r, g);
    } else if (g.st == State::LOCKPICK) {
        UI::drawBox(r, 340, 240, 600, 200,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "ВЗЛОМ ЗАМКА: ЖМИ [ПРОБЕЛ] В ЗЕЛЁНОЙ ЗОНЕ",
                     365, 270, 2, UI::COL_WHITE);
        UI::fillRect(r, 390, 330, 500, 30, UI::COL_DIM);
        UI::fillRect(r, 580, 330, 120, 30, UI::COL_GREEN);
        int cx = 390 + (int)(g.lpCursor * 490);
        UI::fillRect(r, cx, 322, 10, 46, UI::COL_WHITE);
    } else if (g.st == State::SAFE) {
        UI::drawBox(r, 330, 220, 620, 250,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "ВЗЛОМ СЕЙФА (ЦИФРЫ 0-9 + ENTER)",
                     385, 250, 2, UI::COL_ORANGE);
        UI::drawText(r, g.safeHint, 385, 300, 2, UI::COL_WHITE);
        UI::drawText(r, "КОД: [ " + g.safeInput + " ]",
                     465, 360, 3, UI::COL_GREEN);
    } else if (g.st == State::DIALOG) {
        UI::drawBox(r, 120, 540, 1040, 145,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, g.dlgLines[g.dlgIdx],
                     150, 575, 2, UI::COL_WHITE);
        UI::drawText(r, "НАЖМИ [ПРОБЕЛ] ЧТОБЫ ПРОДОЛЖИТЬ...",
                     150, 635, 2, UI::COL_ORANGE);
    }
}



