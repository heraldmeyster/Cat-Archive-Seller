#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include "sprites.hpp"

enum class BldgType {
    SHOP, SALOON, CASINO, POLICE, DON_OFFICE
};

struct Building {
    BldgType type;
    std::string name, loot, bossName;
    int x, y, w, h;
    int actReq; // 0 = всегда открыто, 1..3 = сюжетный акт
    bool robbed;
};

struct Campfire { int x, y; };

namespace World {

inline void drawBoneSign(SDL_Renderer* r, int cx, int cy, SDL_Color col) {
    // Костяной томагавк / череп-символ фронтира над зданием
    UI::fillRect(r, cx - 18, cy - 3, 36, 6, col);
    UI::fillRect(r, cx - 22, cy - 6, 6, 12, col);
    UI::fillRect(r, cx + 16, cy - 6, 6, 12, col);
    UI::fillRect(r, cx - 3, cy - 16, 6, 32, {160, 110, 60, 255});
}

inline void drawMapBase(SDL_Renderer* r, float camX, float camY, float t) {
    (void)t;
    // Ночная пустошь и кварталы Стич-Крик (3200x2400)
    UI::fillRect(r, 0, 0, 1280, 720, {28, 24, 22, 255});

    // Горизонтальные авеню (y = 500, 1200, 1900)
    int hRoads[3] = {500, 1200, 1900};
    for (int ry : hRoads) {
        int sy = ry - (int)camY;
        if (sy < -220 || sy > 850) continue;
        Sprites::quad(r, 0, (float)sy, 1280, (float)sy,
                      1280, (float)(sy + 180), 0, (float)(sy + 180),
                      {20, 20, 24, 255}, {32, 32, 38, 255});
        UI::fillRect(r, 0, sy - 10, 1280, 10, {68, 56, 46, 255});
        UI::fillRect(r, 0, sy + 180, 1280, 10, {68, 56, 46, 255});
        for (int wx = 40; wx < 3200; wx += 110) {
            int sx = wx - (int)camX;
            if (sx > -60 && sx < 1340)
                UI::fillRect(r, sx, sy + 88, 52, 4, {180, 155, 110, 130});
        }
    }

    // Вертикальные улицы (x = 750, 1650, 2550)
    int vRoads[3] = {750, 1650, 2550};
    for (int rx : vRoads) {
        int sx = rx - (int)camX;
        if (sx < -220 || sx > 1400) continue;
        Sprites::quad(r, (float)sx, 0, (float)(sx + 170), 0,
                      (float)(sx + 170), 720, (float)sx, 720,
                      {22, 22, 26, 255}, {30, 30, 36, 255});
        for (int wy = 40; wy < 2400; wy += 110) {
            int sy = wy - (int)camY;
            if (sy > -60 && sy < 780)
                UI::fillRect(r, sx + 83, sy, 4, 52, {180, 155, 110, 130});
        }
    }
}

inline void drawBuilding25D(SDL_Renderer* r, const Building& b,
                            float camX, float camY,
                            bool isTarget, float t) {
    float bx = b.x - camX - b.w * 0.5f;
    float by = b.y - camY - b.h;
    if (bx + b.w < -150 || bx > 1430 || by + b.h < -150 || by > 870)
        return;

    SDL_Color neon = b.robbed ? UI::COL_DIM :
                     (isTarget ? UI::COL_ORANGE : UI::COL_CYAN);
    if (b.type == BldgType::POLICE) neon = {65, 130, 240, 255};
    if (b.type == BldgType::CASINO) neon = {240, 190, 45, 255};
    if (b.type == BldgType::DON_OFFICE) neon = UI::COL_RED;

    // 2.5D боковая тень и объёмная стена
    Sprites::quad(r, bx + b.w, by + 12, bx + b.w + 38, by + 40,
                  bx + b.w + 38, by + b.h + 20, bx + b.w, by + b.h,
                  {6, 5, 10, 155}, {6, 5, 10, 35});

    // Разноформенные крыши в стиле фронтира («Костяной томагавк»)
    float roofH = b.h * 0.44f;
    if (b.type == BldgType::SALOON || b.type == BldgType::CASINO) {
        // Ступенчатый высокий вестерн-фасад (False Front)
        Sprites::quad(r, bx + 20, by - 26, bx + b.w - 20, by - 26,
                      bx + b.w, by + roofH, bx, by + roofH,
                      {46, 32, 26, 255}, {28, 20, 18, 255});
        drawBoneSign(r, (int)(bx + b.w * 0.5f), (int)(by - 12), neon);
    } else if (b.type == BldgType::DON_OFFICE) {
        // Особняк Дона с башенками по краям
        Sprites::quad(r, bx + 16, by - 14, bx + b.w + 16, by - 14,
                      bx + b.w, by + roofH, bx, by + roofH,
                      {48, 18, 22, 255}, {26, 12, 16, 255});
        UI::drawBox(r, (int)bx - 8, (int)by - 22, 34, 40,
                    {38, 14, 18, 255}, neon);
        UI::drawBox(r, (int)(bx + b.w - 26), (int)by - 22, 34, 40,
                    {38, 14, 18, 255}, neon);
    } else {
        // Двускатная крыша с коньком
        Sprites::quad(r, bx + 18, by, bx + b.w + 18, by,
                      bx + b.w, by + roofH, bx, by + roofH,
                      {26, 24, 32, 255}, {46, 40, 52, 255});
    }

    // Лицевой фасад, деревянная веранда и витрины
    Sprites::quad(r, bx, by + roofH, bx + b.w, by + roofH,
                  bx + b.w, by + b.h, bx, by + b.h,
                  {56, 44, 46, 255}, {32, 26, 28, 255});
    UI::drawBox(r, (int)bx, (int)(by + roofH), b.w,
                (int)(b.h - roofH), {0,0,0,0}, neon);

    // Окна и центральный вход
    UI::fillRect(r, (int)(bx + 20), (int)(by + b.h - 46), 54, 34,
                 b.robbed ? SDL_Color{20,20,24,255}
                          : SDL_Color{neon.r, neon.g, neon.b, 175});
    UI::fillRect(r, (int)(bx + b.w - 74), (int)(by + b.h - 46), 54, 34,
                 b.robbed ? SDL_Color{20,20,24,255}
                          : SDL_Color{neon.r, neon.g, neon.b, 175});
    UI::fillRect(r, (int)(bx + b.w*0.5f - 20), (int)(by + b.h - 50),
                 40, 50, {14, 12, 18, 255});

    // Неоновая вывеска
    int signW = b.w - 36;
    UI::drawBox(r, (int)(bx + 18), (int)(by + roofH - 14),
                signW, 26, {14, 12, 18, 245}, neon);
    UI::drawText(r, b.name, (int)(bx + 28), (int)(by + roofH - 8), 2, neon);

    // Маркер входа на земле
    if (!b.robbed && (isTarget || b.actReq == 0)) {
        int sx = (int)(b.x - camX), sy = (int)(b.y - camY + 12);
        int p = (int)(t * 5.0f) % 3;
        for (int i = 0; i < 3; ++i) {
            UI::setCol(r, {neon.r, neon.g, neon.b,
                           (uint8_t)(i == p ? 255 : 85)});
            SDL_RenderDrawLine(r, sx - 14, sy + i*9, sx, sy + 6 + i*9);
            SDL_RenderDrawLine(r, sx + 14, sy + i*9, sx, sy + 6 + i*9);
        }
    }
}

inline void drawCampfire(SDL_Renderer* r, int wx, int wy,
                         float camX, float camY, float t) {
    int sx = wx - (int)camX, sy = wy - (int)camY;
    if (sx < -100 || sx > 1380 || sy < -100 || sy > 820) return;
    // Бочка и живой огонь фронтира
    UI::drawBox(r, sx - 12, sy - 16, 24, 28, {55, 42, 34, 255}, {20,16,14,255});
    float flick = 1.0f + 0.12f * std::sin(t * 16.0f + wx);
    Sprites::drawGlow(r, sx, sy - 18, (int)(75 * flick), {255, 110, 15, 150});
    UI::fillRect(r, sx - 6, sy - 24, 12, 10, {255, 180, 40, 230});
}

} // namespace World
