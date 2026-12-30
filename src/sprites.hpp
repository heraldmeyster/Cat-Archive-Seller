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
                *cop = nullptr, *bum = nullptr, *car = nullptr,
                *glow = nullptr;
};
inline TexCache& cache() { static TexCache tc; return tc; }

inline void putAA(uint32_t* px, int w, int h, float fx, float fy,
                  float rad, SDL_Color c, bool shade) {
    int x0 = std::max(0, (int)(fx - rad - 2));
    int x1 = std::min(w - 1, (int)(fx + rad + 2));
    int y0 = std::max(0, (int)(fy - rad - 2));
    int y1 = std::min(h - 1, (int)(fy + rad + 2));
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x) {
            float dx = x - fx, dy = y - fy, d = std::hypot(dx, dy);
            if (d > rad + 1.0f) continue;
            float cov = std::clamp(rad + 0.5f - d, 0.0f, 1.0f);
            float lit = shade ? std::clamp(1.15f - (dx+dy)/(rad*2.6f),
                                           0.65f, 1.35f) : 1.0f;
            uint8_t r = (uint8_t)std::min(255.0f, c.r * lit);
            uint8_t g = (uint8_t)std::min(255.0f, c.g * lit);
            uint8_t b = (uint8_t)std::min(255.0f, c.b * lit);
            uint8_t a = (uint8_t)(c.a * cov);
            if (!a) continue;
            uint32_t dst = px[y * w + x];
            uint8_t da = (dst >> 24) & 0xFF;
            if (a >= 250 || !da)
                px[y * w + x] = (a << 24) | (r << 16) | (g << 8) | b;
            else {
                float fa = a / 255.0f;
                uint8_t nr = (uint8_t)(r*fa + ((dst>>16)&255)*(1-fa));
                uint8_t ng = (uint8_t)(g*fa + ((dst>>8)&255)*(1-fa));
                uint8_t nb = (uint8_t)(b*fa + (dst&255)*(1-fa));
                uint8_t na = (uint8_t)std::min(255, da + a);
                px[y * w + x] = (na << 24) | (nr << 16) | (ng << 8) | nb;
            }
        }
}

inline SDL_Texture* bake(SDL_Renderer* r, int w, int h,
                         const std::vector<Stroke>& st) {
    std::vector<uint32_t> b(w * h, 0);
    for (const auto& s : st) {
        int steps = (int)std::hypot(s.x1 - s.x0, s.y1 - s.y0) + 1;
        for (int i = 0; i <= steps; ++i) {
            float t = (float)i / steps;
            putAA(b.data(), w, h, s.x0 + (s.x1 - s.x0) * t,
                  s.y0 + (s.y1 - s.y0) * t, s.r,
                  {s.cr, s.cg, s.cb, 255}, s.sh);
        }
    }
    SDL_Texture* tex = SDL_CreateTexture(
        r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, w, h);
    SDL_UpdateTexture(tex, nullptr, b.data(), w * 4);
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
            if (d < 1.0f) {
                uint8_t a = (uint8_t)(std::pow(1 - d, 2.2f) * 180);
                gb[y * 256 + x] = (a << 24) | 0xFFFFFF;
            }
        }
    c.glow = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888,
                               SDL_TEXTUREACCESS_STATIC, 256, 256);
    SDL_UpdateTexture(c.glow, nullptr, gb.data(), 256 * 4);
    SDL_SetTextureBlendMode(c.glow, SDL_BLENDMODE_BLEND);

    c.cat = bake(r, 128, 128, {
        {42,85,22,72,4.5f,24,24,30,1},{54,88,52,116,6,20,20,26,1},
        {74,88,76,116,6,20,20,26,1},{64,52,44,102,14,42,46,58,1},
        {64,52,84,102,14,36,40,50,1},{64,50,64,98,15,52,58,72,1},
        {48,46,80,46,6.5f,85,92,112,1},{73,62,73,62,3.2f,255,102,0,0},
        {64,34,64,34,15,22,22,28,1},{52,24,48,12,4,22,22,28,1},
        {76,24,80,12,4,22,22,28,1},{60,35,60,35,3.2f,255,102,0,0},
        {71,35,71,35,3.2f,255,102,0,0},{34,23,94,23,4.5f,64,38,24,1},
        {50,14,78,14,9.5f,82,50,32,1},{48,19,80,19,2,255,102,0,0}
    });
    c.don = bake(r, 128, 128, {
        {52,86,52,116,7.5f,26,22,28,1},{76,86,76,116,7.5f,26,22,28,1},
        {64,56,64,86,24,130,26,34,1},{64,48,64,74,8,238,238,244,1},
        {64,32,64,32,15.5f,218,178,142,1},{36,20,92,20,4.2f,52,34,24,1},
        {50,12,78,12,9,74,48,34,1},{72,38,88,36,2.2f,95,58,36,1},
        {89,36,89,36,2.8f,255,102,0,0}
    });
    c.silas = bake(r, 128, 128, {
        {54,88,54,115,6,235,235,242,1},{74,88,74,115,6,235,235,242,1},
        {64,54,64,96,17,40,44,54,1},{64,33,64,33,14.5f,220,182,146,1},
        {64,24,64,24,15,242,244,248,1},{49,33,79,33,4.5f,20,22,28,1},
        {51,33,77,33,2.2f,255,102,0,0}
    });
    c.cop = bake(r, 128, 128, {
        {54,86,54,115,6.5f,22,34,64,1},{74,86,74,115,6.5f,22,34,64,1},
        {64,54,64,86,18,36,64,122,1},{64,33,64,33,14.5f,218,178,142,1},
        {48,22,80,22,6.5f,28,52,104,1},{73,52,73,52,3,255,102,0,0}
    });
    c.bum = bake(r, 128, 128, {
        {54,88,54,114,6,50,42,36,1},{74,88,74,114,6,50,42,36,1},
        {64,56,64,94,19,78,62,48,1},{64,34,64,34,14,195,155,125,1},
        {52,22,76,22,10,90,45,25,1},{64,42,64,52,9,110,105,100,1}
    });
    // Детализированный ретро-седан (128x64): колёса, крылья, капот, крыша
    c.car = bake(r, 128, 64, {
        {28,12,28,52,8,18,18,22,0},{96,12,96,52,8,18,18,22,0},
        {24,32,104,32,19,170,170,180,1},{14,22,14,42,5,210,210,220,1},
        {114,22,114,42,5,210,210,220,1},{44,32,84,32,15,215,215,225,1},
        {82,20,82,44,5,30,45,62,0},{38,21,38,43,4,30,45,62,0},
        {115,20,115,20,3,255,220,120,0},{115,44,115,44,3,255,220,120,0}
    });
}

inline void drawGlow(SDL_Renderer* r, int cx, int cy, int rad, SDL_Color c) {
    ensureTextures(r);
    SDL_SetTextureColorMod(cache().glow, c.r, c.g, c.b);
    SDL_SetTextureAlphaMod(cache().glow, c.a);
    SDL_Rect dst = {cx - rad, cy - rad, rad * 2, rad * 2};
    SDL_RenderCopy(r, cache().glow, nullptr, &dst);
}

inline void quad(SDL_Renderer* r, float x0, float y0, float x1, float y1,
                 float x2, float y2, float x3, float y3,
                 SDL_Color cT, SDL_Color cB) {
    SDL_Vertex v[4] = {{{x0,y0},cT,{0,0}},{{x1,y1},cT,{1,0}},
                       {{x2,y2},cB,{1,1}},{{x3,y3},cB,{0,1}}};
    int idx[6] = {0, 1, 2, 0, 2, 3};
    SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
}

inline void drawCar(SDL_Renderer* r, float sx, float sy,
                    bool right, SDL_Color tint) {
    ensureTextures(r);
    drawGlow(r, (int)(sx + 64), (int)(sy + 38), 64, {6, 5, 10, 160});
    SDL_SetTextureColorMod(cache().car, tint.r, tint.g, tint.b);
    SDL_Rect dst = {(int)sx, (int)sy, 128, 64};
    SDL_RenderCopyEx(r, cache().car, nullptr, &dst, 0.0, nullptr,
                     right ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL);
    int lx = right ? (int)(sx + 132) : (int)(sx - 12);
    drawGlow(r, lx, (int)(sy + 32), 62, {255, 215, 130, 135});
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
    drawGlow(r, right ? (x+75) : (x-25), y+36, 85, {255, 225, 130, 115});
    drawTex(r, cache().cop, x, y, sc, !right, 0, false);
}
inline void drawBum(SDL_Renderer* r, int x, int y, int sc, float t) {
    ensureTextures(r); drawTex(r, cache().bum, x, y, sc, false, t, false);
}
} // namespace Sprites


