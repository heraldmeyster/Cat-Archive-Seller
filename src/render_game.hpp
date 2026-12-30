#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include <cmath>
#include "ui_retro.hpp"
#include "world3d.hpp"

enum class State {
    TITLE, DIALOG, STREET, INTERIOR, LOCKPICK, SAFE, CASINO, SALOON, BOSS
};

struct Bullet3D { float x, y, z, vx, vz; bool fromPlayer; };
struct Campfire3D { float x, z; };

struct GameData {
    State st = State::TITLE;
    int act = 1, hp = 100, cash = 150, wanted = 0, curBldg = -1;
    float px = 440, pz = 340, timeSec = 0, dashCd = 0;
    int mouseX = 640, mouseY = 360;
    bool moving = false, showWardrobe = false, paused = false, menuHelp = false, quitReq = false;
    int menuIdx = 0;
    bool hasCoat = false, hasBoots = false, hasHat = false;

    Cam3D cam;
    std::vector<Building3D> bldgs;
    std::vector<Campfire3D> fires;
    std::vector<Bum3D> bums;
    std::vector<Cop3D> cops;
    std::vector<Car3D> cars;
    std::vector<std::string> dlgLines;
    int dlgIdx = 0;
    State nextAfterDlg = State::STREET;

    float lpCursor = 0.0f, lpDir = 1.7f;
    int safePins = 0;
    float safeCur = 0.0f, safeDir = 2.0f;
    std::string casinoMsg = "СТАВКА $100: [SPACE] БРОСИТЬ КОСТИ";
    int lastRoll = 0;
    std::string bossName = "ОХРАННИК";
    float bx = 0, bz = 260, bTimer = 0;
    int bossHp = 150, bossMaxHp = 150;
    std::vector<Bullet3D> bullets;
};

inline void drawMenu3D(SDL_Renderer* r, bool isPause, int sel, bool help) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    UI::fillRect(r, 0, 0, 1280, 720, {8, 6, 12, (uint8_t)(isPause ? 195 : 145)});
    UI::drawBox(r, 340, 115, 600, 480, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "CR: CAT ARCHIVE SELLER [3D]", 375, 145, 3, UI::COL_ORANGE);
    UI::drawText(r, isPause ? "// ПАУЗА В СТИЧ-КРИК" : "// ПОЛНОЕ 3D ИЗДАНИЕ v1.0", 375, 182, 2, UI::COL_CYAN);
    if (help) {
        UI::drawBox(r, 370, 225, 540, 270, {22, 18, 28, 255}, UI::COL_CYAN);
        UI::drawText(r, "WASD - ДВИЖЕНИЕ | Q/E - КАМЕРА", 390, 255, 2, UI::COL_WHITE);
        UI::drawText(r, "SHIFT - РЫВОК | F - ДЕЙСТВИЕ/ВЗЛОМ", 390, 295, 2, UI::COL_WHITE);
        UI::drawText(r, "ЛКМ/ПРОБЕЛ - ОГОНЬ | TAB - ГАРДЕРОБ", 390, 335, 2, UI::COL_WHITE);
        UI::drawText(r, "[ESC / ENTER - НАЗАД]", 390, 435, 2, UI::COL_GREEN);
        return;
    }
    std::vector<std::string> items = isPause
        ? std::vector<std::string>{"ПРОДОЛЖИТЬ", "НОВАЯ ИГРА", "УПРАВЛЕНИЕ", "ВЫХОД"}
        : std::vector<std::string>{"НАЧАТЬ 3D РЕЙД", "УПРАВЛЕНИЕ", "ВЫХОД"};
    for (int i = 0; i < (int)items.size(); ++i) {
        int by = 235 + i * 74;
        bool act = (i == sel);
        UI::drawBox(r, 380, by, 520, 56, act ? SDL_Color{55,28,12,255} : SDL_Color{22,18,28,255},
                    act ? UI::COL_ORANGE : UI::COL_DIM);
        UI::drawText(r, (act ? "> " : "  ") + items[i], 405, by + 19, 2, act ? UI::COL_WHITE : UI::COL_CYAN);
    }
    UI::drawText(r, "BY CAESAR REVERSE // @RECAESARVERSE", 425, 695, 2, {255,102,0,150});
}

inline void drawHud3D(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 1015, 4, 249, 16, {255, 102, 0, 50});
    UI::drawText(r, "01000011 CAESAR // 3D ENGINE", 1022, 8, 1, UI::COL_ORANGE);
    UI::drawBox(r, 16, 22, 370, 54, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "АКТ " + std::to_string(g.act) + " // [F] ДЕЙСТВИЕ [ESC] МЕНЮ", 28, 30, 2, UI::COL_ORANGE);
    UI::drawText(r, "[Q/E] КАМЕРА  [TAB] ГАРДЕРОБ", 28, 52, 2, UI::COL_CYAN);
    UI::drawBox(r, 930, 22, 334, 72, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "$" + std::to_string(g.cash), 946, 30, 3, UI::COL_GREEN);
    for (int i = 0; i < 5; ++i)
        UI::fillRect(r, 946 + i * 24, 62, 18, 16, (i < (g.hp + 19)/20) ? UI::COL_RED : UI::COL_DIM);
    UI::drawBox(r, 1155, 30, 96, 54, {15, 25, 18, 255}, UI::COL_GREEN);
    UI::drawText(r, "КЛИНКИ", 1167, 50, 2, UI::COL_GREEN);

    int cx = 82, cy = 625, rad = 58;
    UI::drawBox(r, cx - rad, cy - rad, rad * 2, rad * 2, {18,22,28,180}, UI::COL_CYAN);
    for (const auto& b : g.bldgs) {
        int bx = cx - 44 + (int)((b.x / 3200.0f) * 88), by = cy + 36 - (int)((b.z / 2400.0f) * 72);
        UI::fillRect(r, bx - 3, by - 3, 6, 6, b.robbed ? UI::COL_DIM : UI::COL_GREEN);
    }
    UI::fillRect(r, cx - 47 + (int)((g.px/3200.0f)*88), cy + 33 - (int)((g.pz/2400.0f)*72), 6, 6, UI::COL_ORANGE);
    UI::drawText(r, "BY CAESAR REVERSE // @RECAESARVERSE", 160, 698, 2, {255,102,0,145});
}

inline void renderScene(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 0, 0, 1280, 390, {14, 11, 20, 255});
    UI::fillRect(r, 0, 390, 1280, 330, {22, 19, 20, 255});
    static std::vector<Tri3D> tris;
    tris.clear(); tris.reserve(1400);

    if (g.st == State::INTERIOR || g.st == State::BOSS) {
        pushQuad(tris, {-450,0,-250}, {450,0,-250}, {450,0,450}, {-450,0,450}, {42,34,38,255}, g.cam);
        pushBox(tris, {0,90,450}, {900,180,20}, {54,42,46,255}, g.cam);
        pushBox(tris, {0,35,380}, {70,70,60}, {24,28,34,255}, g.cam);
        pushBox(tris, {0,35,348}, {50,50,4}, UI::COL_GREEN, g.cam);
        World3D::buildCat3D(tris, g.cam, g.px, 0, g.pz, g.timeSec, g.moving, g.hasCoat, g.hasBoots, g.hasHat);
        if (g.st == State::BOSS) {
            World3D::buildNpc3D(tris, g.cam, g.bx, 0, g.bz, g.timeSec, (g.act == 3) ? 1 : 3, 1.35f);
            for (const auto& b : g.bullets)
                pushBox(tris, {b.x,34,b.z}, {8,8,16}, b.fromPlayer ? UI::COL_ORANGE : UI::COL_RED, g.cam);
        }
    } else {
        for (float rz : {450.0f, 1150.0f, 1850.0f})
            if (std::abs(rz - g.pz) < 1300)
                pushQuad(tris, {0,1,rz-90}, {3200,1,rz-90}, {3200,1,rz+90}, {0,1,rz+90}, {30,30,36,255}, g.cam);
        for (const auto& b : g.bldgs)
            if (std::hypot(b.x - g.px, b.z - g.pz) < 1600)
                World3D::buildBuilding3D(tris, g.cam, b, b.actReq == g.act);
        for (const auto& f : g.fires) {
            pushBox(tris, {f.x,14,f.z}, {22,28,22}, {65,48,36,255}, g.cam);
            pushBox(tris, {f.x,32,f.z}, {14,12,14}, UI::COL_ORANGE, g.cam);
        }
        for (const auto& bm : g.bums) World3D::buildNpc3D(tris, g.cam, bm.x, 0, bm.z, g.timeSec, 4);
        for (const auto& cp : g.cops) World3D::buildNpc3D(tris, g.cam, cp.x, 0, cp.z, g.timeSec, 3);
        for (const auto& c : g.cars)
            if (std::hypot(c.x - g.px, c.z - g.pz) < 1500) World3D::buildCar3D(tris, g.cam, c);
        if (g.act == 3) World3D::buildNpc3D(tris, g.cam, g.px - 42, 0, g.pz - 15, g.timeSec, 2);
        World3D::buildCat3D(tris, g.cam, g.px, 0, g.pz, g.timeSec, g.moving, g.hasCoat, g.hasBoots, g.hasHat);
    }
    flushTris(r, tris);

    if (g.st == State::TITLE) { drawMenu3D(r, false, g.menuIdx, g.menuHelp); return; }
    if (g.st == State::STREET) {
        for (const auto& b : g.bldgs) {
            float sx, sy;
            if (std::hypot(b.x - g.px, b.z - g.pz) < 850 &&
                project(toCamSpace({b.x, b.h + 45, b.z}, g.cam), sx, sy))
                UI::drawText(r, b.name + " [F]", (int)sx - 75, (int)sy, 2, b.robbed ? UI::COL_DIM : UI::COL_ORANGE);
        }
    }
    if (g.st == State::BOSS) {
        UI::drawBox(r, 400, 102, 480, 32, UI::COL_PANEL, UI::COL_RED);
        UI::fillRect(r, 404, 106, (472 * g.bossHp) / g.bossMaxHp, 24, UI::COL_RED);
        UI::drawText(r, g.bossName, 415, 110, 2, UI::COL_WHITE);
    }
    drawHud3D(r, g);

    if (g.paused) drawMenu3D(r, true, g.menuIdx, g.menuHelp);
    else if (g.showWardrobe) {
        UI::drawBox(r, 320, 150, 640, 340, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "3D ГАРДЕРОБ КОТА [TAB]", 355, 175, 2, UI::COL_ORANGE);
        UI::drawText(r, g.hasCoat ? "1. ПЛАЩ UNDERPAW (+СКОРОСТЬ)" : "1. [НЕТ ПЛАЩА]", 355, 235, 2, UI::COL_WHITE);
        UI::drawText(r, g.hasBoots ? "2. САПОГИ TABI (-УРОН)" : "2. [НЕТ САПОГ]", 355, 285, 2, UI::COL_WHITE);
        UI::drawText(r, g.hasHat ? "3. ШЛЯПА ТОМАГАВК (+УРОН)" : "3. [НЕТ ШЛЯПЫ]", 355, 335, 2, UI::COL_WHITE);
        UI::drawText(r, "[H] ЛЕЧЕНИЕ ЗА $200", 355, 405, 2, UI::COL_CYAN);
    } else if (g.st == State::LOCKPICK || g.st == State::SAFE) {
        float cur = (g.st == State::SAFE) ? g.safeCur : g.lpCursor;
        UI::drawBox(r, 340, 240, 600, 210, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, (g.st == State::SAFE) ? "СЕЙФ: 3 РАЗА [ПРОБЕЛ] В ЗЕЛЁНОЙ" : "ДВЕРЬ: [ПРОБЕЛ] В ЗЕЛЁНОЙ", 365, 270, 2, UI::COL_WHITE);
        UI::fillRect(r, 390, 335, 500, 30, UI::COL_DIM);
        UI::fillRect(r, 580, 335, 120, 30, UI::COL_GREEN);
        UI::fillRect(r, 390 + (int)(cur * 490), 327, 10, 46, UI::COL_WHITE);
    } else if (g.st == State::CASINO) {
        UI::drawBox(r, 320, 220, 640, 220, UI::COL_PANEL, {240,190,45,255});
        UI::drawText(r, "КАЗИНО [ESC - ВЫХОД]", 355, 245, 2, {240,190,45,255});
        UI::drawText(r, g.casinoMsg, 355, 305, 2, UI::COL_WHITE);
    } else if (g.st == State::SALOON) {
        UI::drawBox(r, 320, 220, 640, 220, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, "САЛУН [ESC - ВЫХОД]", 355, 245, 2, UI::COL_ORANGE);
        UI::drawText(r, "[1] БУРБОН ($100)  [2] ОТКУП ($250)", 355, 310, 2, UI::COL_GREEN);
    } else if (g.st == State::DIALOG) {
        UI::drawBox(r, 120, 540, 1040, 145, UI::COL_PANEL, UI::COL_ORANGE);
        UI::drawText(r, g.dlgLines[g.dlgIdx], 150, 575, 2, UI::COL_WHITE);
        UI::drawText(r, "НАЖМИ [ПРОБЕЛ]...", 150, 635, 2, UI::COL_ORANGE);
    }
}





