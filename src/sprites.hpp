#pragma once
#include <SDL.h>
#include <cmath>
#include <cstdint>
#include <algorithm>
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
            int sp = (int)std::sqrt((float)(curR * curR - dy * dy));
            SDL_RenderDrawLine(r, cx - sp, cy + dy, cx + sp, cy + dy);
        }
    }
}

inline void drawPill(SDL_Renderer* r, int x, int y, int w, int h,
                     SDL_Color fill, SDL_Color rim) {
    UI::fillRect(r, x + 1, y, w - 2, h, fill);
    UI::fillRect(r, x, y + 1, w, h - 2, fill);
    UI::setCol(r, rim);
    SDL_RenderDrawLine(r, x + 1, y, x + w - 2, y);
    SDL_RenderDrawLine(r, x + 1, y + h - 1, x + w - 2, y + h - 1);
    SDL_RenderDrawLine(r, x, y + 1, x, y + h - 2);
    SDL_RenderDrawLine(r, x + w - 1, y + 1, x + w - 1, y + h - 2);
}

inline void drawShadow(SDL_Renderer* r, int cx, int cy, int rx, int ry) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    for (int dy = -ry; dy <= ry; ++dy) {
        float n = (float)dy / ry;
        int sp = (int)(rx * std::sqrt(std::max(0.0f, 1.0f - n * n)));
        UI::setCol(r, {6, 5, 10, 145});
        SDL_RenderDrawLine(r, cx - sp, cy + dy, cx + sp, cy + dy);
    }
}

inline void drawStreetMap(SDL_Renderer* r, float t) {
    (void)t;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    UI::fillRect(r, 0, 70, 1280, 195, {48, 42, 38, 255});
    UI::fillRect(r, 0, 555, 1280, 165, {48, 42, 38, 255});
    for (int x = 0; x < 1280; x += 40) {
        UI::fillRect(r, x, 70, 2, 195, {34, 30, 28, 255});
        UI::fillRect(r, x, 555, 2, 165, {34, 30, 28, 255});
    }
    UI::fillRect(r, 0, 258, 1280, 8, {72, 66, 60, 255});
    UI::fillRect(r, 0, 552, 1280, 8, {72, 66, 60, 255});
    UI::fillRect(r, 0, 266, 1280, 132, {26, 26, 30, 255});
    UI::fillRect(r, 0, 398, 1280, 22, {38, 44, 32, 255});
    UI::fillRect(r, 0, 420, 1280, 132, {26, 26, 30, 255});

    for (int x = 15; x < 1280; x += 95) {
        UI::fillRect(r, x, 330, 48, 4, {160, 145, 110, 150});
        UI::fillRect(r, x, 484, 48, 4, {160, 145, 110, 150});
    }
    int poles[3] = {210, 640, 1070};
    for (int px : poles) {
        UI::fillRect(r, px, 352, 6, 54, {20, 20, 24, 255});
        UI::fillRect(r, px - 5, 346, 16, 8, UI::COL_ORANGE);
        drawGlow(r, px + 3, 355, 92, {255, 102, 0, 80});
    }
}

inline void drawShopBuilding(SDL_Renderer* r, int x, int y,
                             const std::string& title,
                             bool robbed, bool active, float t) {
    int bx = x - 115, by = y - 165, bw = 230, bh = 165;
    SDL_Color neon = robbed ? UI::COL_DIM :
                     (active ? UI::COL_ORANGE : UI::COL_CYAN);
    UI::fillRect(r, bx + 18, by + 22, bw, bh, {0, 0, 0, 125});
    UI::fillRect(r, bx, by, bw, 76, {28, 24, 32, 255});
    UI::drawBox(r, bx, by, bw, 76, {0,0,0,0}, {65, 60, 72, 255});
    UI::fillRect(r, bx, by + 76, bw, 89, {44, 36, 42, 255});
    UI::drawBox(r, bx, by + 76, bw, 89, {0,0,0,0}, neon);

    SDL_Color shopW = robbed ? SDL_Color{20, 20, 25, 255}
                             : SDL_Color{255, 115, 20, 200};
    UI::fillRect(r, bx + 16, by + 122, 64, 36, shopW);
    UI::fillRect(r, bx + 150, by + 122, 64, 36, shopW);
    UI::fillRect(r, bx + 95, by + 118, 40, 47, {16, 14, 18, 255});
    UI::drawBox(r, bx + 22, by + 48, bw - 44, 26,
                {14, 12, 18, 245}, neon);
    UI::drawText(r, title, bx + 32, by + 54, 2, neon);

    if (!robbed && active) {
        int pulse = (int)(t * 5.0f) % 3;
        for (int i = 0; i < 3; ++i) {
            UI::setCol(r, {45, 215, 95, (uint8_t)(i == pulse ? 255 : 90)});
            int cy = y + 6 + i * 10;
            SDL_RenderDrawLine(r, x - 14, cy, x, cy + 7);
            SDL_RenderDrawLine(r, x + 14, cy, x, cy + 7);
        }
    }
}

inline void drawCar(SDL_Renderer* r, float fx, float fy,
                    bool right, SDL_Color body) {
    int x = (int)fx, y = (int)fy;
    UI::fillRect(r, x + 8, y + 10, 104, 48, {0, 0, 0, 145});
    UI::fillRect(r, x, y, 104, 46, body);
    UI::drawBox(r, x, y, 104, 46, {0,0,0,0}, {20,20,24,255});
    UI::fillRect(r, x + 22, y + 6, 56, 34,
                 {(uint8_t)(body.r + 30), (uint8_t)(body.g + 30),
                  (uint8_t)(body.b + 30), 255});
    UI::fillRect(r, right ? (x + 66) : (x + 18), y + 8,
                 14, 30, {22, 32, 46, 255});
    drawGlow(r, right ? (x + 120) : (x - 18), y + 23, 38,
             {255, 210, 120, 95});
}

inline void drawCat(SDL_Renderer* r, int x, int y,
                    int sc, bool flip, float t, bool mov) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    int dir = flip ? -1 : 1;
    float w = mov ? std::sin(t * 14.0f) : 0.0f;
    int bob = mov ? (int)(std::abs(std::cos(t * 14.0f)) * 3 * s) : 0;

    drawShadow(r, cx, y + (int)(66 * s), (int)(22 * s), (int)(7 * s));
    drawPill(r, cx - (int)(10 * s), cy + (int)((16 + w * 6) * s),
             (int)(8 * s), (int)(18 * s), {26, 26, 32, 255}, {10, 10, 14, 255});
    drawPill(r, cx + (int)(2 * s), cy + (int)((16 - w * 6) * s),
             (int)(8 * s), (int)(18 * s), {26, 26, 32, 255}, {10, 10, 14, 255});

    int coatY = cy - (int)(4 * s) - bob;
    int sw = (int)(w * 3 * s);
    drawPill(r, cx - (int)(16 * s) + sw, coatY,
             (int)(32 * s), (int)(30 * s), {42, 46, 58, 255}, {12, 12, 16, 255});
    UI::fillRect(r, cx - (int)(13 * s) + sw, coatY + (int)(2 * s),
                 (int)(10 * s), (int)(24 * s), {64, 70, 88, 255});
    UI::fillRect(r, cx + dir * (int)(5 * s), coatY + (int)(8 * s),
                 (int)(4 * s), (int)(6 * s), UI::COL_ORANGE);

    int headY = coatY - (int)(16 * s);
    drawPill(r, cx - (int)(11 * s), headY,
             (int)(22 * s), (int)(18 * s), {22, 22, 28, 255}, {8, 8, 10, 255});
    int ex = cx + dir * (int)(3 * s);
    UI::fillRect(r, ex - (int)(5 * s), headY + (int)(7 * s),
                 (int)(4 * s), (int)(3 * s), UI::COL_ORANGE);
    UI::fillRect(r, ex + (int)(2 * s), headY + (int)(7 * s),
                 (int)(4 * s), (int)(3 * s), UI::COL_ORANGE);

    int hatY = headY - (int)(8 * s);
    drawPill(r, cx - (int)(20 * s), hatY + (int)(6 * s),
             (int)(40 * s), (int)(6 * s), {56, 34, 22, 255}, {16, 10, 8, 255});
    drawPill(r, cx - (int)(12 * s), hatY - (int)(4 * s),
             (int)(24 * s), (int)(12 * s), {76, 46, 30, 255}, {16, 10, 8, 255});
    UI::fillRect(r, cx - (int)(11 * s), hatY + (int)(4 * s),
                 (int)(22 * s), (int)(2 * s), UI::COL_ORANGE);
}

inline void drawDon(SDL_Renderer* r, int x, int y, int sc, float t) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    drawShadow(r, cx, y + (int)(66 * s), (int)(25 * s), (int)(8 * s));
    int bodyY = cy - (int)(6 * s);
    drawPill(r, cx - (int)(19 * s), bodyY,
             (int)(38 * s), (int)(28 * s), {120, 24, 32, 255}, {18, 8, 10, 255});
    UI::fillRect(r, cx - (int)(5 * s), bodyY + (int)(2 * s),
                 (int)(10 * s), (int)(16 * s), {235, 235, 240, 255});
    int headY = bodyY - (int)(16 * s);
    drawPill(r, cx - (int)(11 * s), headY,
             (int)(22 * s), (int)(17 * s), {215, 175, 140, 255}, {20, 14, 12, 255});
    drawPill(r, cx - (int)(19 * s), headY - (int)(2 * s),
             (int)(38 * s), (int)(5 * s), {48, 32, 24, 255}, {12, 8, 8, 255});
    int cigX = cx + (int)(6 * s), cigY = headY + (int)(11 * s);
    UI::fillRect(r, cigX + (int)(8 * s), cigY, (int)(3 * s), (int)(3 * s), UI::COL_ORANGE);
    int sy = cigY - (int)std::fmod(t * 20.0f, 22.0f);
    UI::fillRect(r, cigX + (int)(9 * s), sy, (int)(4 * s), (int)(4 * s), {200, 200, 215, 140});
}

inline void drawSilas(SDL_Renderer* r, int x, int y, int sc) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    drawShadow(r, cx, y + (int)(66 * s), (int)(20 * s), (int)(7 * s));
    int bodyY = cy - (int)(5 * s);
    drawPill(r, cx - (int)(15 * s), bodyY,
             (int)(30 * s), (int)(30 * s), {38, 42, 52, 255}, {12, 12, 16, 255});
    int headY = bodyY - (int)(16 * s);
    drawPill(r, cx - (int)(10 * s), headY,
             (int)(20 * s), (int)(17 * s), {218, 180, 145, 255}, {18, 14, 12, 255});
    drawPill(r, cx - (int)(12 * s), headY - (int)(5 * s),
             (int)(24 * s), (int)(9 * s), {238, 240, 245, 255}, {30, 30, 36, 255});
    drawPill(r, cx - (int)(11 * s), headY + (int)(4 * s),
             (int)(22 * s), (int)(6 * s), {20, 22, 28, 255}, UI::COL_ORANGE);
}

inline void drawCop(SDL_Renderer* r, int x, int y, int sc, bool right) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    drawGlow(r, right ? (cx + (int)(45 * s)) : (cx - (int)(45 * s)),
             cy, (int)(50 * s), {255, 225, 130, 80});
    drawShadow(r, cx, y + (int)(66 * s), (int)(21 * s), (int)(7 * s));
    int bodyY = cy - (int)(5 * s);
    drawPill(r, cx - (int)(16 * s), bodyY,
             (int)(32 * s), (int)(24 * s), {34, 62, 118, 255}, {12, 16, 28, 255});
    int headY = bodyY - (int)(15 * s);
    drawPill(r, cx - (int)(10 * s), headY,
             (int)(20 * s), (int)(16 * s), {215, 175, 140, 255}, {18, 14, 12, 255});
    drawPill(r, cx - (int)(12 * s), headY - (int)(5 * s),
             (int)(24 * s), (int)(7 * s), {28, 52, 102, 255}, {10, 14, 24, 255});
}

} // namespace Sprites


