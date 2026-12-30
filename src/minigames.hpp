#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include "ui_retro.hpp"
#include "world_map.hpp"

enum class State {
    TITLE, DIALOG, STREET, INTERIOR, LOCKPICK, SAFE, CASINO, SALOON, BOSS
};

struct Bullet { float x, y, vx, vy; bool fromPlayer; };
struct Car { float x, y, vx, vy; bool horiz; SDL_Color col; };
struct Bum { float x, y; std::string tip; };
struct Cop { float x, y, vx, vy; };

struct GameData {
    State st = State::TITLE;
    int act = 1, hp = 100, cash = 150, wanted = 0, curBldg = -1;
    float px = 420, py = 580, camX = 0, camY = 200, timeSec = 0, dashCd = 0;
    int mouseX = 640, mouseY = 360;
    bool flip = false, moving = false, showWardrobe = false;
    bool paused = false, menuHelp = false, quitReq = false;
    int menuIdx = 0;
    bool hasCoat = false, hasBoots = false, hasHat = false;

    std::vector<Building> bldgs;
    std::vector<Campfire> fires;
    std::vector<Bum> bums;
    std::vector<Cop> cops;
    std::vector<Car> cars;

    std::vector<std::string> dlgLines;
    int dlgIdx = 0;
    State nextAfterDlg = State::STREET;

    float lpCursor = 0.0f, lpDir = 1.7f;
    std::string safeSecret = "7391", safeInput = "", safeHint = "";
    std::string casinoMsg = "СТАВКА $100: [SPACE] БРОСИТЬ КОСТИ";
    int lastRoll = 0;

    std::string bossName = "ОХРАННИК";
    float bx = 960, by = 360, bTimer = 0;
    int bossHp = 150, bossMaxHp = 150;
    std::vector<Bullet> bullets;
};

inline void drawOverlays(SDL_Renderer* r, const GameData& g) {
    if (g.st == State::LOCKPICK) {
        UI::drawBox(r, 340, 240, 600, 200, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "ВЗЛОМ ЗАМКА: ЖМИ [ПРОБЕЛ] В ЗЕЛЁНОЙ ЗОНЕ",
                     365, 270, 2, UI::COL_WHITE);
        UI::fillRect(r, 390, 330, 500, 30, UI::COL_DIM);
        UI::fillRect(r, 580, 330, 120, 30, UI::COL_GREEN);
        int cx = 390 + (int)(g.lpCursor * 490);
        UI::fillRect(r, cx, 322, 10, 46, UI::COL_WHITE);
    } else if (g.st == State::SAFE) {
        UI::drawBox(r, 330, 220, 620, 250, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "ВЗЛОМ СЕЙФА (ЦИФРЫ 0-9 + ENTER)",
                     385, 250, 2, UI::COL_ORANGE);
        UI::drawText(r, g.safeHint, 385, 300, 2, UI::COL_WHITE);
        UI::drawText(r, "КОД: [ " + g.safeInput + " ]",
                     465, 360, 3, UI::COL_GREEN);
    } else if (g.st == State::CASINO) {
        UI::drawBox(r, 310, 210, 660, 280, UI::COL_PANEL, {240,190,45,255});
        UI::drawText(r, "КАЗИНО 'ЗОЛОТОЙ ЧЕРЕП' [ESC - ВЫЙТИ]",
                     355, 240, 2, {240,190,45,255});
        UI::drawText(r, g.casinoMsg, 355, 305, 2, UI::COL_WHITE);
        if (g.lastRoll > 0)
            UI::drawText(r, "ВЫПАЛО: " + std::to_string(g.lastRoll),
                         490, 365, 3, UI::COL_GREEN);
    } else if (g.st == State::SALOON) {
        UI::drawBox(r, 310, 210, 660, 280, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "САЛУН 'КОСТЯНОЙ ТОМАГАВК' [ESC - ВЫЙТИ]",
                     345, 240, 2, UI::COL_ORANGE);
        UI::drawText(r, "[1] БУРБОН ФРОНТИРА ($100 -> +50 HP)",
                     355, 305, 2, UI::COL_GREEN);
        UI::drawText(r, "[2] СБРОСИТЬ РОЗЫСК У БАРМЕНА ($250)",
                     355, 355, 2, UI::COL_CYAN);
    } else if (g.st == State::DIALOG) {
        UI::drawBox(r, 120, 540, 1040, 145, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, g.dlgLines[g.dlgIdx], 150, 575, 2, UI::COL_WHITE);
        UI::drawText(r, "НАЖМИ [ПРОБЕЛ] ЧТОБЫ ПРОДОЛЖИТЬ...",
                     150, 635, 2, UI::COL_ORANGE);
    }
}
