#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include "ui_retro.hpp"
#include "sprites.hpp"

enum class State {
    TITLE, DIALOG, STREET, LOCKPICK, SAFE, BOSS
};

struct Bullet {
    float x, y, vx, vy;
    bool fromPlayer;
};

struct Shop {
    std::string name, item;
    int x, y;
    bool robbed;
};

struct GameData {
    State st = State::TITLE;
    int act = 1, hp = 100, cash = 0, curShop = -1;
    float px = 180, py = 470, timeSec = 0;
    bool flip = false, moving = false;

    std::vector<Shop> shops;
    std::vector<std::string> dlgLines;
    int dlgIdx = 0;
    State nextAfterDlg = State::STREET;

    float lpCursor = 0.0f, lpDir = 1.6f;
    std::string safeSecret = "7391", safeInput = "";
    std::string safeHint = "ENTER 4 DIGITS";

    std::string bossName = "DON CORD";
    float bx = 960, by = 360, bTimer = 0;
    int bossHp = 180, bossMaxHp = 180;
    std::vector<Bullet> bullets;
};

inline void renderScene(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 0, 0, 1280, 720, UI::COL_BG);

    if (g.st == State::TITLE) {
        UI::drawBox(r, 240, 180, 800, 340,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "CR: CAT ARCHIVE SELLER",
                     310, 230, 4, UI::COL_ORANGE);
        UI::drawText(r, "STITCH CREEK // BY CAESAR REVERSE",
                     320, 290, 2, UI::COL_WHITE);
        UI::drawText(r, "PRESS [ENTER] TO START",
                     410, 410, 3, UI::COL_GREEN);
        Sprites::drawCat(r, 600, 320, 4, false, g.timeSec, true);
        return;
    }

    for (int y = 120; y < 680; y += 40)
        for (int x = 0; x < 1280; x += 40)
            Sprites::drawTile(r, (y < 240) ? 1 : 0, x, y, 40);

    for (size_t i = 0; i < g.shops.size(); ++i) {
        const auto& s = g.shops[i];
        SDL_Color c = s.robbed ? UI::COL_DIM : UI::COL_ORANGE;
        UI::drawBox(r, s.x - 70, s.y - 80, 160, 90,
                    {30, 24, 35, 255}, c);
        UI::drawText(r, s.name, s.x - 60, s.y - 65, 2, c);
        UI::drawText(r, s.robbed ? "EMPTY" : "[E] RAID",
                     s.x - 45, s.y - 30, 2, UI::COL_WHITE);
    }

    if (g.act == 1)
        Sprites::drawDonCord(r, 520, 230, 4, g.timeSec);
    if (g.act == 3)
        Sprites::drawSilas(r, (int)g.px - 55, (int)g.py + 10, 4);

    Sprites::drawCat(r, (int)g.px, (int)g.py, 4,
                     g.flip, g.timeSec, g.moving);

    if (g.st == State::BOSS) {
        Sprites::drawDonCord(r, (int)g.bx, (int)g.by, 5, g.timeSec);
        for (const auto& b : g.bullets) {
            SDL_Color bc = b.fromPlayer ? UI::COL_ORANGE : UI::COL_RED;
            UI::fillRect(r, (int)b.x, (int)b.y, 12, 6, bc);
        }
        UI::drawBox(r, 400, 75, 480, 32, UI::COL_PANEL, UI::COL_RED);
        int barW = (472 * g.bossHp) / g.bossMaxHp;
        UI::fillRect(r, 404, 79, barW, 24, UI::COL_RED);
        UI::drawText(r, g.bossName, 415, 83, 2, UI::COL_WHITE);
    }

    UI::drawBox(r, 20, 15, 1240, 50, UI::COL_PANEL, UI::COL_ORANGE);
    std::string hud = "ACT " + std::to_string(g.act) +
                      " // HP: " + std::to_string(g.hp) +
                      " // CASH: $" + std::to_string(g.cash);
    UI::drawText(r, hud, 40, 30, 2, UI::COL_ORANGE);
    UI::drawText(r, "WASD: MOVE | E: RAID | SPACE: ACTION",
                 680, 30, 2, UI::COL_WHITE);

    if (g.st == State::LOCKPICK) {
        UI::drawBox(r, 340, 240, 600, 200,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "LOCKPICK: [SPACE] IN GREEN ZONE",
                     370, 270, 2, UI::COL_WHITE);
        UI::fillRect(r, 390, 330, 500, 30, UI::COL_DIM);
        UI::fillRect(r, 580, 330, 120, 30, UI::COL_GREEN);
        int curX = 390 + (int)(g.lpCursor * 490);
        UI::fillRect(r, curX, 322, 10, 46, UI::COL_WHITE);
    } else if (g.st == State::SAFE) {
        UI::drawBox(r, 340, 220, 600, 250,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "CRACK SAFE (0-9 + ENTER)",
                     410, 250, 2, UI::COL_ORANGE);
        UI::drawText(r, g.safeHint, 410, 300, 2, UI::COL_WHITE);
        UI::drawText(r, "CODE: [ " + g.safeInput + " ]",
                     460, 360, 3, UI::COL_GREEN);
    } else if (g.st == State::DIALOG) {
        UI::drawBox(r, 120, 540, 1040, 140,
                    UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, g.dlgLines[g.dlgIdx],
                     150, 575, 2, UI::COL_WHITE);
        UI::drawText(r, "PRESS [SPACE] TO CONTINUE...",
                     150, 630, 2, UI::COL_ORANGE);
    }
}
