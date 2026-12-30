#pragma once
#include <SDL.h>
#include <cmath>
#include "minigames.hpp"
#include "menu.hpp"

inline void drawRadar(SDL_Renderer* r, const GameData& g) {
    int cx = 82, cy = 625, rad = 58;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    for (int dy = -rad; dy <= rad; ++dy) {
        int sp = (int)std::sqrt((float)(rad * rad - dy * dy));
        UI::setCol(r, {18, 22, 28, 230});
        SDL_RenderDrawLine(r, cx - sp, cy + dy, cx + sp, cy + dy);
    }
    // Здания на радаре (мир 3200x2400)
    for (const auto& b : g.bldgs) {
        int bx = cx - 44 + (int)((b.x / 3200.0f) * 88);
        int by = cy - 36 + (int)((b.y / 2400.0f) * 72);
        SDL_Color bc = b.robbed ? UI::COL_DIM : UI::COL_GREEN;
        if (b.type == BldgType::CASINO) bc = {240, 190, 45, 255};
        if (b.type == BldgType::SALOON) bc = UI::COL_CYAN;
        if (b.type == BldgType::DON_OFFICE) bc = UI::COL_RED;
        UI::fillRect(r, bx - 3, by - 3, 6, 6, bc);
    }
    int rx = cx - 44 + (int)((g.px / 3200.0f) * 88);
    int ry = cy - 36 + (int)((g.py / 2400.0f) * 72);
    UI::fillRect(r, rx - 3, ry - 3, 6, 6, UI::COL_ORANGE);

    UI::setCol(r, UI::COL_CYAN);
    for (int a = 0; a < 360; a += 3) {
        float ang = a * 3.14159f / 180.0f;
        SDL_RenderDrawPoint(r, cx + (int)(std::cos(ang) * rad),
                            cy + (int)(std::sin(ang) * rad));
    }
    UI::drawBox(r, cx - 10, cy - rad - 8, 20, 18, UI::COL_BG, UI::COL_WHITE);
    UI::drawText(r, "N", cx - 5, cy - rad - 5, 2, UI::COL_WHITE);
}

inline void drawCtwHud(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 1015, 4, 249, 16, {255, 102, 0, 50});
    UI::drawText(r, "01000011 CAESAR // 03:15", 1022, 8, 1, UI::COL_ORANGE);

    UI::drawBox(r, 16, 22, 350, 54, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "АКТ " + std::to_string(g.act) + " // СТИЧ-КРИК [ESC]",
                 28, 30, 2, UI::COL_ORANGE);
    UI::drawText(r, "[TAB] ГАРДЕРОБ  [E] ВХОД/БОМЖ",
                 28, 52, 2, UI::COL_CYAN);

    UI::drawBox(r, 930, 22, 334, 72, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "$" + std::to_string(g.cash), 946, 30, 3, UI::COL_GREEN);

    int hearts = (g.hp + 19) / 20;
    for (int i = 0; i < 5; ++i)
        UI::fillRect(r, 946 + i * 24, 62, 18, 16,
                     (i < hearts) ? UI::COL_RED : UI::COL_DIM);
    for (int i = 0; i < 3; ++i)
        UI::drawText(r, "*", 1080 + i * 18, 32, 2,
                     (i < g.wanted) ? UI::COL_ORANGE : UI::COL_DIM);

    UI::drawBox(r, 1155, 30, 96, 54, {15, 25, 18, 255}, UI::COL_GREEN);
    UI::drawText(r, "КЛИНКИ", 1167, 50, 2, UI::COL_GREEN);

    drawRadar(r, g);
    UI::drawText(r, "BY CAESAR REVERSE // @RECAESARVERSE",
                 160, 698, 2, {255, 102, 0, 145});
}

inline void drawWardrobeMenu(SDL_Renderer* r, const GameData& g) {
    UI::drawBox(r, 310, 130, 660, 450, UI::COL_PANEL, UI::COL_ORANGE);
    UI::drawText(r, "АРХИВНЫЙ ГАРДЕРОБ КОТА [TAB - ЗАКРЫТЬ]",
                 345, 155, 2, UI::COL_ORANGE);

    UI::drawBox(r, 340, 195, 600, 68, {24, 22, 30, 255},
                g.hasCoat ? UI::COL_GREEN : UI::COL_DIM);
    UI::drawText(r, g.hasCoat ? "1. ПЛАЩ UNDERPAW (+СКОРОСТЬ БЕГА)"
                              : "1. [ЗАБЛОКИРОВАНО - СТАРЫЙ БАРХАТ]",
                 360, 220, 2, g.hasCoat ? UI::COL_WHITE : UI::COL_DIM);

    UI::drawBox(r, 340, 275, 600, 68, {24, 22, 30, 255},
                g.hasBoots ? UI::COL_GREEN : UI::COL_DIM);
    UI::drawText(r, g.hasBoots ? "2. САПОГИ 0-23 TABI (-40% УРОНА)"
                               : "2. [ЗАБЛОКИРОВАНО - ТЁМНЫЙ АРХИВ]",
                 360, 300, 2, g.hasBoots ? UI::COL_WHITE : UI::COL_DIM);

    UI::drawBox(r, 340, 355, 600, 68, {24, 22, 30, 255},
                g.hasHat ? UI::COL_GREEN : UI::COL_DIM);
    UI::drawText(r, g.hasHat ? "3. ШЛЯПА 'ТОМАГАВК' (+УРОН КЛИНКОВ)"
                             : "3. [ЗАБЛОКИРОВАНО - СЕКОНД У ПОЛИЦИИ]",
                 360, 380, 2, g.hasHat ? UI::COL_WHITE : UI::COL_DIM);

    UI::drawBox(r, 340, 440, 600, 68, {24, 22, 30, 255}, UI::COL_CYAN);
    UI::drawText(r, "[H] ПЕРЕВЯЗКА НА МЕСТЕ ($200 -> 100 HP)",
                 360, 465, 2, UI::COL_CYAN);
}

inline void renderScene(SDL_Renderer* r, const GameData& g) {
    UI::fillRect(r, 0, 0, 1280, 720, UI::COL_BG);

    if (g.st == State::TITLE) {
        World::drawMapBase(r, 150, 220, g.timeSec);
        for (size_t i = 0; i < g.bldgs.size(); ++i)
            World::drawBuilding25D(r, g.bldgs[i], 150, 220, i == 0, g.timeSec);
        Menu::drawMainOrPause(r, false, g.menuIdx, g.menuHelp, g.timeSec);
        return;
    }

    if (g.st == State::INTERIOR || g.st == State::BOSS) {
        UI::fillRect(r, 120, 110, 1040, 560, {34, 28, 34, 255});
        UI::drawBox(r, 120, 110, 1040, 560, {0,0,0,0}, UI::COL_ORANGE);
        for (int rx = 200; rx <= 560; rx += 180) {
            UI::drawBox(r, rx, 160, 120, 40, {55, 40, 45, 255}, UI::COL_DIM);
            UI::drawText(r, "АРХИВ", rx + 24, 172, 2, UI::COL_WHITE);
        }
        UI::drawBox(r, 960, 170, 110, 110, {22, 24, 30, 255}, UI::COL_GREEN);
        UI::drawText(r, "СЕЙФ [E]", 970, 215, 2, UI::COL_GREEN);
        Sprites::drawCat(r, (int)g.px, (int)g.py, 3, g.flip, g.timeSec, g.moving);
    } else {
        World::drawMapBase(r, g.camX, g.camY, g.timeSec);
        for (const auto& f : g.fires)
            World::drawCampfire(r, f.x, f.y, g.camX, g.camY, g.timeSec);
        for (const auto& b : g.bldgs)
            World::drawBuilding25D(r, b, g.camX, g.camY,
                                   b.actReq == g.act, g.timeSec);
        for (const auto& bm : g.bums)
            Sprites::drawBum(r, (int)(bm.x - g.camX), (int)(bm.y - g.camY),
                             3, g.timeSec);
        for (const auto& c : g.cars)
            Sprites::drawCar(r, c.x - g.camX, c.y - g.camY,
                             c.vx >= 0, c.col);
        for (const auto& cp : g.cops)
            Sprites::drawCop(r, (int)(cp.x - g.camX), (int)(cp.y - g.camY),
                             3, cp.vx >= 0);

        int sx = (int)(g.px - g.camX), sy = (int)(g.py - g.camY);
        if (g.act == 3) Sprites::drawSilas(r, sx - 48, sy + 8, 3);
        Sprites::drawCat(r, sx, sy, 3, g.flip, g.timeSec, g.moving);
    }

    if (g.st == State::BOSS) {
        UI::setCol(r, {255, 102, 0, 120});
        SDL_RenderDrawLine(r, (int)g.px + 30, (int)g.py + 30,
                           g.mouseX, g.mouseY);
        UI::drawBox(r, g.mouseX - 8, g.mouseY - 8, 16, 16,
                    {0,0,0,0}, UI::COL_ORANGE);
        if (g.act == 3) Sprites::drawDon(r, (int)g.bx, (int)g.by, 4, g.timeSec);
        else Sprites::drawCop(r, (int)g.bx, (int)g.by, 4, false);

        for (const auto& b : g.bullets)
            UI::fillRect(r, (int)b.x, (int)b.y, 12, 6,
                         b.fromPlayer ? UI::COL_ORANGE : UI::COL_RED);
        UI::drawBox(r, 400, 102, 480, 32, UI::COL_PANEL, UI::COL_RED);
        int bw = (472 * g.bossHp) / g.bossMaxHp;
        UI::fillRect(r, 404, 106, bw, 24, UI::COL_RED);
        UI::drawText(r, g.bossName, 415, 110, 2, UI::COL_WHITE);
    }

    drawCtwHud(r, g);
    if (g.paused)
        Menu::drawMainOrPause(r, true, g.menuIdx, g.menuHelp, g.timeSec);
    else if (g.showWardrobe)
        drawWardrobeMenu(r, g);
    else
        drawOverlays(r, g);
}




