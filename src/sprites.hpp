#pragma once
#include <algorithm>
#include "world_gfx.hpp"

namespace Sprites {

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
        float norm = (float)dy / ry;
        float val = std::max(0.0f, 1.0f - norm * norm);
        int span = (int)(rx * std::sqrt(val));
        UI::setCol(r, {6, 5, 10, 145});
        SDL_RenderDrawLine(r, cx - span, cy + dy, cx + span, cy + dy);
    }
}

inline void drawCat(SDL_Renderer* r, int x, int y,
                    int sc, bool flip, float t, bool mov) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    int dir = flip ? -1 : 1;
    float walk = mov ? std::sin(t * 14.0f) : 0.0f;
    int bob = mov ? (int)(std::abs(std::cos(t * 14.0f)) * 3 * s) : 0;

    drawShadow(r, cx, y + (int)(66 * s), (int)(22 * s), (int)(7 * s));

    int tx = cx - dir * (int)(16 * s);
    int ty = cy + (int)(14 * s) + (int)(walk * 4 * s);
    drawPill(r, tx - (int)(6 * s), ty, (int)(12 * s), (int)(5 * s),
             {22, 22, 28, 255}, {10, 10, 12, 255});

    int lLeg = (int)(walk * 6 * s), rLeg = -(int)(walk * 6 * s);
    drawPill(r, cx - (int)(10 * s), cy + (int)(16 * s) + lLeg,
             (int)(8 * s), (int)(18 * s),
             {26, 26, 32, 255}, {10, 10, 14, 255});
    drawPill(r, cx + (int)(2 * s), cy + (int)(16 * s) + rLeg,
             (int)(8 * s), (int)(18 * s),
             {26, 26, 32, 255}, {10, 10, 14, 255});

    int coatY = cy - (int)(4 * s) - bob;
    int sway = (int)(walk * 3 * s);
    drawPill(r, cx - (int)(16 * s) + sway, coatY,
             (int)(32 * s), (int)(30 * s),
             {42, 46, 58, 255}, {12, 12, 16, 255});
    UI::fillRect(r, cx - (int)(13 * s) + sway, coatY + (int)(2 * s),
                 (int)(10 * s), (int)(24 * s), {64, 70, 88, 255});
    drawPill(r, cx - (int)(11 * s), coatY - (int)(2 * s),
             (int)(22 * s), (int)(9 * s),
             {85, 92, 112, 255}, {14, 14, 18, 255});
    UI::fillRect(r, cx + dir * (int)(5 * s), coatY + (int)(8 * s),
                 (int)(4 * s), (int)(6 * s), UI::COL_ORANGE);

    int headY = coatY - (int)(16 * s);
    drawPill(r, cx - (int)(11 * s), headY,
             (int)(22 * s), (int)(18 * s),
             {22, 22, 28, 255}, {8, 8, 10, 255});
    int ex = cx + dir * (int)(3 * s);
    UI::fillRect(r, ex - (int)(5 * s), headY + (int)(7 * s),
                 (int)(4 * s), (int)(3 * s), UI::COL_ORANGE);
    UI::fillRect(r, ex + (int)(2 * s), headY + (int)(7 * s),
                 (int)(4 * s), (int)(3 * s), UI::COL_ORANGE);

    int hatY = headY - (int)(8 * s);
    drawPill(r, cx - (int)(20 * s), hatY + (int)(6 * s),
             (int)(40 * s), (int)(6 * s),
             {56, 34, 22, 255}, {16, 10, 8, 255});
    drawPill(r, cx - (int)(12 * s), hatY - (int)(4 * s),
             (int)(24 * s), (int)(12 * s),
             {76, 46, 30, 255}, {16, 10, 8, 255});
    UI::fillRect(r, cx - (int)(11 * s), hatY + (int)(4 * s),
                 (int)(22 * s), (int)(2 * s), UI::COL_ORANGE);
}

inline void drawDon(SDL_Renderer* r, int x, int y, int sc, float t) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    drawShadow(r, cx, y + (int)(66 * s), (int)(25 * s), (int)(8 * s));

    drawPill(r, cx - (int)(11 * s), cy + (int)(16 * s),
             (int)(9 * s), (int)(18 * s),
             {28, 24, 28, 255}, {10, 10, 12, 255});
    drawPill(r, cx + (int)(2 * s), cy + (int)(16 * s),
             (int)(9 * s), (int)(18 * s),
             {28, 24, 28, 255}, {10, 10, 12, 255});

    int bodyY = cy - (int)(6 * s);
    drawPill(r, cx - (int)(19 * s), bodyY,
             (int)(38 * s), (int)(28 * s),
             {120, 24, 32, 255}, {18, 8, 10, 255});
    UI::fillRect(r, cx - (int)(16 * s), bodyY + (int)(2 * s),
                 (int)(10 * s), (int)(22 * s), {155, 36, 46, 255});
    UI::fillRect(r, cx - (int)(5 * s), bodyY + (int)(2 * s),
                 (int)(10 * s), (int)(16 * s), {235, 235, 240, 255});
    UI::fillRect(r, cx - (int)(2 * s), bodyY + (int)(4 * s),
                 (int)(4 * s), (int)(13 * s), {30, 30, 35, 255});

    int headY = bodyY - (int)(16 * s);
    drawPill(r, cx - (int)(11 * s), headY,
             (int)(22 * s), (int)(17 * s),
             {215, 175, 140, 255}, {20, 14, 12, 255});
    drawPill(r, cx - (int)(19 * s), headY - (int)(2 * s),
             (int)(38 * s), (int)(5 * s),
             {48, 32, 24, 255}, {12, 8, 8, 255});
    drawPill(r, cx - (int)(12 * s), headY - (int)(10 * s),
             (int)(24 * s), (int)(10 * s),
             {68, 44, 32, 255}, {12, 8, 8, 255});

    int cigX = cx + (int)(6 * s), cigY = headY + (int)(11 * s);
    UI::fillRect(r, cigX, cigY, (int)(10 * s), (int)(3 * s),
                 {90, 55, 35, 255});
    UI::fillRect(r, cigX + (int)(8 * s), cigY, (int)(3 * s), (int)(3 * s),
                 UI::COL_ORANGE);
    int sy = cigY - (int)std::fmod(t * 20.0f, 22.0f);
    UI::fillRect(r, cigX + (int)(9 * s), sy, (int)(4 * s), (int)(4 * s),
                 {200, 200, 215, 140});
}

inline void drawSilas(SDL_Renderer* r, int x, int y, int sc) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    drawShadow(r, cx, y + (int)(66 * s), (int)(20 * s), (int)(7 * s));

    drawPill(r, cx - (int)(10 * s), cy + (int)(24 * s),
             (int)(9 * s), (int)(10 * s),
             {240, 240, 245, 255}, {20, 20, 25, 255});
    drawPill(r, cx + (int)(2 * s), cy + (int)(24 * s),
             (int)(9 * s), (int)(10 * s),
             {240, 240, 245, 255}, {20, 20, 25, 255});

    int bodyY = cy - (int)(5 * s);
    drawPill(r, cx - (int)(15 * s), bodyY,
             (int)(30 * s), (int)(30 * s),
             {38, 42, 52, 255}, {12, 12, 16, 255});
    UI::fillRect(r, cx - (int)(12 * s), bodyY + (int)(2 * s),
                 (int)(8 * s), (int)(24 * s), {60, 66, 82, 255});

    int headY = bodyY - (int)(16 * s);
    drawPill(r, cx - (int)(10 * s), headY,
             (int)(20 * s), (int)(17 * s),
             {218, 180, 145, 255}, {18, 14, 12, 255});
    drawPill(r, cx - (int)(12 * s), headY - (int)(5 * s),
             (int)(24 * s), (int)(9 * s),
             {238, 240, 245, 255}, {30, 30, 36, 255});
    drawPill(r, cx - (int)(11 * s), headY + (int)(4 * s),
             (int)(22 * s), (int)(6 * s),
             {20, 22, 28, 255}, UI::COL_ORANGE);
}

inline void drawCop(SDL_Renderer* r, int x, int y, int sc, bool right) {
    float s = sc / 3.0f;
    int cx = x + (int)(30 * s), cy = y + (int)(32 * s);
    drawGlow(r, right ? (cx + (int)(45 * s)) : (cx - (int)(45 * s)),
             cy, (int)(50 * s), {255, 225, 130, 80});
    drawShadow(r, cx, y + (int)(66 * s), (int)(21 * s), (int)(7 * s));

    drawPill(r, cx - (int)(10 * s), cy + (int)(16 * s),
             (int)(8 * s), (int)(18 * s),
             {22, 34, 64, 255}, {10, 12, 18, 255});
    drawPill(r, cx + (int)(2 * s), cy + (int)(16 * s),
             (int)(8 * s), (int)(18 * s),
             {22, 34, 64, 255}, {10, 12, 18, 255});

    int bodyY = cy - (int)(5 * s);
    drawPill(r, cx - (int)(16 * s), bodyY,
             (int)(32 * s), (int)(24 * s),
             {34, 62, 118, 255}, {12, 16, 28, 255});
    UI::fillRect(r, cx + (int)(4 * s), bodyY + (int)(5 * s),
                 (int)(5 * s), (int)(5 * s), UI::COL_ORANGE);

    int headY = bodyY - (int)(15 * s);
    drawPill(r, cx - (int)(10 * s), headY,
             (int)(20 * s), (int)(16 * s),
             {215, 175, 140, 255}, {18, 14, 12, 255});
    drawPill(r, cx - (int)(12 * s), headY - (int)(5 * s),
             (int)(24 * s), (int)(7 * s),
             {28, 52, 102, 255}, {10, 14, 24, 255});
}

} // namespace Sprites

