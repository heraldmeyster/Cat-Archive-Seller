#pragma once
#include <SDL.h>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <vector>
#include "ui_retro.hpp"

namespace Sprites {

struct Stroke { float x0, y0, x1, y1, r; uint8_t cr, cg, cb; bool sh; };
struct TexCache {
    SDL_Texture *cat = nullptr, *don = nullptr, *silas = nullptr,
                *cop = nullptr, *glow = nullptr;
};
inline TexCache& cache() { static TexCache tc; return tc; }

inline void putAA(uint32_t* px, float fx, float fy, float rad,
                  SDL_Color c, bool shade) {
    int x0 = std::max(0, (int)(fx - rad - 2)), x1 = std::min(127, (int)(fx + rad + 2));
    int y0 = std::max(0, (int)(fy - rad - 2)), y1 = std::min(127, (int)(fy + rad + 2));
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x) {
            float dx = x - fx, dy = y - fy, d = std::hypot(dx, dy);
            if (d > rad + 1.0f) continue;
            float cov = std::clamp(rad + 0.5f - d, 0.0f, 1.0f);
            float lit = shade ? std::clamp(1.15f - (dx+dy)/(rad*2.6f), 0.65f, 1.35f) : 1.0f;
            uint8_t r = (uint8_t)std::min(255.0f, c.r * lit);
            uint8_t g = (uint8_t)std::min(255.0f, c.g * lit);
            uint8_t b = (uint8_t)std::min(255.0f, c.b * lit);
            uint8_t a = (uint8_t)(c.a * cov);
            if (!a) continue;
            uint32_t dst = px[y * 128 + x];
            uint8_t da = (dst >> 24) & 0xFF;
            if (a >= 250 || !da) px[y * 128 + x] = (a << 24) | (r << 16) | (g << 8) | b;
            else {
                float fa = a / 255.0f;
                uint8_t nr = (uint8_t)(r * fa + ((dst >> 16) & 255) * (1 - fa));
                uint8_t ng = (uint8_t)(g * fa + ((dst >> 8) & 255) * (1 - fa));
                uint8_t nb = (uint8_t)(b * fa + (dst & 255) * (1 - fa));
                px[y * 128 + x] = ((uint8_t)std::min(255, da + a) << 24) | (nr << 16) | (ng << 8) | nb;
            }
        }
}

inline SDL_Texture* bakeChar(SDL_Renderer* r, const std::vector<Stroke>& st) {
    std::vector<uint32_t> b(128 * 128, 0);
    for (const auto& s : st) {
        int steps = (int)std::hypot(s.x1 - s.x0, s.y1 - s.y0) + 1;
        for (int i = 0; i <= steps; ++i) {
            float t = (float)i / steps;
            putAA(b.data(), s.x0 + (s.x1 - s.x0) * t, s.y0 + (s.y1 - s.y0) * t,
                  s.r, {s.cr, s.cg, s.cb, 255}, s.sh);
        }
    }
    SDL_Texture* tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC, 128, 128);
    SDL_UpdateTexture(tex, nullptr, b.data(), 128 * 4);
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(tex, SDL_ScaleModeBest);
    return tex;
}

inline void ensureTextures(SDL_Renderer* r) {
    auto& c = cache();
    if (c.cat) return;
    std::vector<uint32_t> gb(256 * 256, 0);
    for (int y = 0; y < 256; ++y)
        for (int x = 0; x < 256; ++x) {
            float d = std::hypot(x - 128.0f, y - 128.0f) / 128.0f;
            if (d < 1.0f) gb[y * 256 + x] = ((uint8_t)(std::pow(1 - d, 2.2f) * 180) << 24) | 0xFFFFFF;
        }
    c.glow = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, 256, 256);
    SDL_UpdateTexture(c.glow, nullptr, gb.data(), 256 * 4);
    SDL_SetTextureBlendMode(c.glow, SDL_BLENDMODE_BLEND);

    c.cat = bakeChar(r, {
        {42,85,22,72,4.5f,24,24,30,1}, {54,88,52,116,6,20,20,26,1}, {74,88,76,116,6,20,20,26,1},
        {64,52,44,102,14,42,46,58,1}, {64,52,84,102,14,36,40,50,1}, {64,50,64,98,15,52,58,72,1},
        {48,46,80,46,6.5f,85,92,112,1}, {73,62,73,62,3.2f,255,102,0,0}, {64,34,64,34,15,22,22,28,1},
        {52,24,48,12,4,22,22,28,1}, {76,24,80,12,4,22,22,28,1}, {60,35,60,35,3.2f,255,102,0,0},
        {71,35,71,35,3.2f,255,102,0,0}, {34,23,94,23,4.5f,64,38,24,1},
        {50,14,78,14,9.5f,82,50,32,1}, {48,19,80,19,2,255,102,0,0}
    });
    c.don = bakeChar(r, {
        {52,86,52,116,7.5f,26,22,28,1}, {76,86,76,116,7.5f,26,22,28,1},
        {64,56,64,86,24,130,26,34,1}, {64,48,64,74,8,238,238,244,1}, {64,32,64,32,15.5f,218,178,142,1},
        {36,20,92,20,4.2f,52,34,24,1}, {50,12,78,12,9,74,48,34,1},
        {72,38,88,36,2.2f,95,58,36,1}, {89,36,89,36,2.8f,255,102,0,0}
    });
    c.silas = bakeChar(r, {
        {54,88,54,115,6,235,235,242,1}, {74,88,74,115,6,235,235,242,1},
        {64,54,64,96,17,40,44,54,1}, {64,33,64,33,14.5f,220,182,146,1},
        {64,24,64,24,15,242,244,248,1}, {49,33,79,33,4.5f,20,22,28,1}, {51,33,77,33,2.2f,255,102,0,0}
    });
    c.cop = bakeChar(r, {
        {54,86,54,115,6.5f,22,34,64,1}, {74,86,74,115,6.5f,22,34,64,1},
        {64,54,64,86,18,36,64,122,1}, {64,33,64,33,14.5f,218,178,142,1},
        {48,22,80,22,6.5f,28,52,104,1}, {73,52,73,52,3,255,102,0,0}
    });
}

inline void drawGlow(SDL_Renderer* r, int cx, int cy, int rad, SDL_Color col) {
    ensureTextures(r);
    SDL_SetTextureColorMod(cache().glow, col.r, col.g, col.b);
    SDL_SetTextureAlphaMod(cache().glow, col.a);
    SDL_Rect dst = {cx - rad, cy - rad, rad * 2, rad * 2};
    SDL_RenderCopy(r, cache().glow, nullptr, &dst);
}

inline void quad(SDL_Renderer* r, float x0, float y0, float x1, float y1,
                 float x2, float y2, float x3, float y3, SDL_Color cT, SDL_Color cB) {
    SDL_Vertex v[4] = {{{x0,y0},cT,{0,0}}, {{x1,y1},cT,{1,0}},
                       {{x2,y2},cB,{1,1}}, {{x3,y3},cB,{0,1}}};
    int idx[6] = {0, 1, 2, 0, 2, 3};
    SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
}

inline void drawStreetMap(SDL_Renderer* r, float t) {
    (void)t; ensureTextures(r);
    quad(r, 0, 70, 1280, 70, 1280, 265, 0, 265, {36,32,30,255}, {58,50,46,255});
    quad(r, 0, 555, 1280, 555, 1280, 720, 0, 720, {58,50,46,255}, {34,30,28,255});
    quad(r, 0, 265, 1280, 265, 1280, 400, 0, 400, {20,20,24,255}, {32,32,38,255});
    quad(r, 0, 400, 1280, 400, 1280, 422, 0, 422, {42,48,34,255}, {28,34,24,255});
    quad(r, 0, 422, 1280, 422, 1280, 555, 0, 555, {32,32,38,255}, {20,20,24,255});
    for (int x = 15; x < 1280; x += 95) {
        UI::fillRect(r, x, 330, 48, 3, {180, 160, 120, 140});
        UI::fillRect(r, x, 486, 48, 3, {180, 160, 120, 140});
    }
    for (int px : {210, 640, 1070}) {
        UI::fillRect(r, px, 352, 6, 54, {22, 22, 26, 255});
        UI::fillRect(r, px - 5, 346, 16, 7, UI::COL_ORANGE);
        drawGlow(r, px + 3, 360, 140, {255, 102, 0, 130});
    }
}

inline void drawShopBuilding(SDL_Renderer* r, int x, int y, const std::string& title,
                             bool robbed, bool active, float t) {
    float bx = (float)(x - 115), by = (float)(y - 165);
    SDL_Color neon = robbed ? UI::COL_DIM : (active ? UI::COL_ORANGE : UI::COL_CYAN);
    quad(r, bx+230, by+10, bx+264, by+35, bx+264, by+183, bx+230, by+165, {6,5,10,150}, {6,5,10,40});
    quad(r, bx+14, by, bx+244, by, bx+230, by+76, bx, by+76, {24,20,30,255}, {44,38,52,255});
    quad(r, bx, by+76, bx+230, by+76, bx+230, by+165, bx, by+165, {52,42,48,255}, {30,24,30,255});
    UI::drawBox(r, (int)bx, (int)(by + 76), 230, 89, {0,0,0,0}, neon);
    SDL_Color wT = robbed ? SDL_Color{22,22,26,255} : SDL_Color{255,140,40,220};
    SDL_Color wB = robbed ? SDL_Color{16,16,20,255} : SDL_Color{190,65,10,220};
    quad(r, bx+16, by+118, bx+80, by+118, bx+80, by+156, bx+16, by+156, wT, wB);
    quad(r, bx+150, by+118, bx+214, by+118, bx+214, by+156, bx+150, by+156, wT, wB);
    UI::fillRect(r, (int)(bx + 95), (int)(by + 116), 40, 49, {14, 12, 18, 255});
    if (!robbed) drawGlow(r, x, y - 20, 120, {255, 110, 20, 95});
    UI::drawBox(r, (int)(bx + 22), (int)(by + 48), 186, 26, {14,12,18,245}, neon);
    UI::drawText(r, title, (int)(bx + 32), (int)(by + 54), 2, neon);
    if (!robbed && active) {
        int p = (int)(t * 5.0f) % 3;
        for (int i = 0; i < 3; ++i) {
            UI::setCol(r, {45, 215, 95, (uint8_t)(i == p ? 255 : 90)});
            int cy = y + 8 + i * 10;
            SDL_RenderDrawLine(r, x - 14, cy, x, cy + 7);
            SDL_RenderDrawLine(r, x + 14, cy, x, cy + 7);
        }
    }
}

inline void drawCar(SDL_Renderer* r, float fx, float fy, bool right, SDL_Color b) {
    ensureTextures(r);
    SDL_Color rf = {(uint8_t)std::min(255, b.r+45), (uint8_t)std::min(255, b.g+45),
                    (uint8_t)std::min(255, b.b+45), 255};
    quad(r, fx, fy, fx+104, fy, fx+104, fy+46, fx, fy+46, rf, b);
    quad(r, fx+22, fy+6, fx+78, fy+6, fx+78, fy+40, fx+22, fy+40, rf, b);
    float gx = right ? (fx + 66) : (fx + 18);
    quad(r, gx, fy+8, gx+14, fy+8, gx+14, fy+38, gx, fy+38, {55,75,95,255}, {20,28,38,255});
    drawGlow(r, (int)(right ? (fx+125) : (fx-20)), (int)(fy+23), 65, {255,215,130,140});
}

inline void drawTex(SDL_Renderer* r, SDL_Texture* tex, int x, int y,
                    int sc, bool flip, float t, bool mov) {
    int sz = (int)(76 * (sc / 3.0f));
    int bob = mov ? (int)(std::abs(std::sin(t * 14.0f)) * 4) : 0;
    double tilt = mov ? std::sin(t * 14.0f) * 3.5 : 0.0;
    drawGlow(r, x + sz/2, y + sz - 6, sz/2, {10, 8, 14, 180});
    SDL_Rect dst = {x - 8, y - 6 - bob, sz, sz};
    SDL_RenderCopyEx(r, tex, nullptr, &dst, tilt, nullptr,
                     flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

inline void drawCat(SDL_Renderer* r, int x, int y, int sc, bool fl, float t, bool m) {
    ensureTextures(r); drawTex(r, cache().cat, x, y, sc, fl, t, m);
}
inline void drawDon(SDL_Renderer* r, int x, int y, int sc, float t) {
    ensureTextures(r); drawTex(r, cache().don, x, y, sc, false, t, false);
    drawGlow(r, x+52, (int)(y+16-std::fmod(t*22.0f, 26.0f)), 14, {220,220,235,130});
}
inline void drawSilas(SDL_Renderer* r, int x, int y, int sc) {
    ensureTextures(r); drawTex(r, cache().silas, x, y, sc, false, 0, false);
}
inline void drawCop(SDL_Renderer* r, int x, int y, int sc, bool right) {
    ensureTextures(r);
    drawGlow(r, right ? (x+75) : (x-25), y+36, 85, {255,225,130,115});
    drawTex(r, cache().cop, x, y, sc, !right, 0, false);
}
} // namespace Sprites


