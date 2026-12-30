#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include "ui_retro.hpp"
#include "sprites.hpp"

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
    bool flip = false, moving = false;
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

inline void drawWatermark(SDL_Renderer* r) {
    // Фирменный бинарный бейдж CAESAR в правом верхнем углу
    UI::fillRect(r, 1110, 4, 154, 14, {255, 102, 0, 45});
    UI::drawText(r, "01000011 CAESAR", 1116, 7, 1, UI::COL_ORANGE);
    // Полупрозрачная вотермарка внизу экрана
    UI::drawText(r, "BY CAESAR REVERSE // @RECAESARVERSE",
                 18, 698, 2, {255, 102, 0, 140});
}

inline void drawCtwHud(SDL_Renderer* r, const GameData& g) {
    UI::drawBox(r, 16, 20, 310, 56, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "АКТ " + std::to_string(g.act) + " // СТИЧ-КРИК",
                 28, 28, 2, UI::COL_ORANGE);
    std::string gear = "ШМОТ: ";
    if (g.hasCoat) gear += "[ПЛАЩ] ";
    if (g.hasBoots) gear += "[ТАБИ]";
    if (!g.hasCoat && !g.hasBoots) gear += "НЕТ";
    UI::drawText(r, gear, 28, 52, 2, UI::COL_CYAN);

    UI::drawBox(r, 930, 20, 334, 72, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "$" + std::to_string(g.cash),
                 946, 28, 3, UI::COL_GREEN);

    int hearts = (g.hp + 19) / 20;
    for (int i = 0; i < 5; ++i) {
        SDL_Color hc = (i < hearts) ? UI::COL_RED : UI::COL_DIM;
        UI::fillRect(r, 946 + i * 24, 60, 18, 16, hc);
    }
    for (int i = 0; i < 3; ++i) {
        SDL_Color sc = (i < g.wanted) ? UI::COL_ORANGE : UI::COL_DIM;
        UI::drawText(r, "*", 1080 + i * 18, 30, 2, sc);
    }
    UI::drawBox(r, 1155, 28, 96, 54, {15, 25, 18, 255}, UI::COL_GREEN);
    UI::drawText(r, "КЛИНКИ", 1167, 48, 2, UI::COL_GREEN);
    drawWatermark(r);
}

inline void renderScene(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 0, 0, 1280, 720, UI::COL_BG);

    if (g.st == State::TITLE) {
        UI::drawBox(r, 220, 150, 840, 400,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "CR: CAT ARCHIVE SELLER",
                     310, 200, 4, UI::COL_ORANGE);
        UI::drawText(r, "НОЧНОЙ СТИЧ-КРИК // BY CAESAR REVERSE",
                     310, 265, 2, UI::COL_WHITE);
        UI::drawText(r, "WASD: ХОДЬБА | SHIFT: РЫВОК | E: ВХОД",
                     320, 315, 2, UI::COL_CYAN);
        UI::drawText(r, "НАЖМИ [ENTER] ЧТОБЫ НАЧАТЬ РЕЙД",
                     340, 455, 3, UI::COL_GREEN);
        Sprites::drawCat(r, 605, 355, 4, false, g.timeSec, true);
        drawWatermark(r);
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
                                      g.shops[i].name,
                                      g.shops[i].robbed, actShop);
        }
        for (const auto& c : g.cars)
            Sprites::drawCar(r, c.x, c.y, c.spd > 0, c.col);

        Sprites::drawCop(r, (int)g.copX, 495, 4, g.copDir > 0);
        if (g.act == 1)
            Sprites::drawDon(r, 380, 215, 4, g.timeSec);
    }

    if (g.act == 3)
        Sprites::drawSilas(r, (int)g.px - 52, (int)g.py + 8, 4);
    Sprites::drawCat(r, (int)g.px, (int)g.py, 4,
                     g.flip, g.timeSec, g.moving);

    if (g.st == State::BOSS) {
        if (g.act == 3)
            Sprites::drawDon(r, (int)g.bx, (int)g.by, 5, g.timeSec);
        else
            Sprites::drawCop(r, (int)g.bx, (int)g.by, 5, false);

        for (const auto& b : g.bullets) {
            SDL_Color bc = b.fromPlayer ? UI::COL_ORANGE : UI::COL_RED;
            UI::fillRect(r, (int)b.x, (int)b.y, 14, 6, bc);
        }
        UI::drawBox(r, 400, 102, 480, 32, UI::COL_PANEL, UI::COL_RED);
        int bw = (472 * g.bossHp) / g.bossMaxHp;
        UI::fillRect(r, 404, 106, bw, 24, UI::COL_RED);
        UI::drawText(r, g.bossName, 415, 110, 2, UI::COL_WHITE);
    }

    drawCtwHud(r, g);

    if (g.st == State::LOCKPICK) {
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


