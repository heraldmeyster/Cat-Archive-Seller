#pragma once
#include <SDL.h>
#include <cmath>
#include <vector>
#include <algorithm>
#include "ui_retro.hpp"

struct Vec3 { float x, y, z; };

struct Tri3D {
    Vec3 a, b, c;
    SDL_Color col;
    float depth;
};

struct Cam3D {
    Vec3 pos = {0, 180, -260};
    float yaw = 0.0f; // Угол поворота камеры вокруг кота
};

inline Vec3 toCamSpace(Vec3 p, const Cam3D& cam) {
    float dx = p.x - cam.pos.x;
    float dy = p.y - cam.pos.y;
    float dz = p.z - cam.pos.z;
    float cs = std::cos(-cam.yaw), sn = std::sin(-cam.yaw);
    return {dx * cs - dz * sn, dy, dx * sn + dz * cs};
}

inline bool project(Vec3 cp, float& sx, float& sy) {
    if (cp.z < 12.0f) return false;
    float fov = 680.0f / cp.z;
    sx = 640.0f + cp.x * fov;
    sy = 390.0f - cp.y * fov;
    return true;
}

inline void pushQuad(std::vector<Tri3D>& list, Vec3 p0, Vec3 p1,
                     Vec3 p2, Vec3 p3, SDL_Color col,
                     const Cam3D& cam, float shade = 1.0f) {
    Vec3 c0 = toCamSpace(p0, cam), c1 = toCamSpace(p1, cam);
    Vec3 c2 = toCamSpace(p2, cam), c3 = toCamSpace(p3, cam);
    if (c0.z < 12 && c1.z < 12 && c2.z < 12 && c3.z < 12) return;
    float d = (c0.z + c1.z + c2.z + c3.z) * 0.25f;
    if (d > 2400.0f) return;
    float fog = std::clamp(1.0f - d / 2400.0f, 0.15f, 1.0f) * shade;
    SDL_Color sc = {
        (uint8_t)std::min(255.0f, col.r * fog),
        (uint8_t)std::min(255.0f, col.g * fog),
        (uint8_t)std::min(255.0f, col.b * fog), col.a
    };
    list.push_back({c0, c1, c2, sc, d});
    list.push_back({c0, c2, c3, sc, d});
}

inline void pushBox(std::vector<Tri3D>& list, Vec3 c, Vec3 sz,
                    SDL_Color base, const Cam3D& cam) {
    float hx = sz.x * 0.5f, hy = sz.y * 0.5f, hz = sz.z * 0.5f;
    Vec3 v[8] = {
        {c.x-hx, c.y-hy, c.z-hz}, {c.x+hx, c.y-hy, c.z-hz},
        {c.x+hx, c.y+hy, c.z-hz}, {c.x-hx, c.y+hy, c.z-hz},
        {c.x-hx, c.y-hy, c.z+hz}, {c.x+hx, c.y-hy, c.z+hz},
        {c.x+hx, c.y+hy, c.z+hz}, {c.x-hx, c.y+hy, c.z+hz}
    };
    pushQuad(list, v[3], v[2], v[6], v[7], base, cam, 1.15f); // Верх
    pushQuad(list, v[0], v[1], v[2], v[3], base, cam, 0.95f); // Перед
    pushQuad(list, v[5], v[4], v[7], v[6], base, cam, 0.70f); // Зад
    pushQuad(list, v[4], v[0], v[3], v[7], base, cam, 0.82f); // Лево
    pushQuad(list, v[1], v[5], v[6], v[2], base, cam, 0.88f); // Право
}

inline void flushTris(SDL_Renderer* r, std::vector<Tri3D>& list) {
    std::sort(list.begin(), list.end(),
              [](const Tri3D& a, const Tri3D& b) { return a.depth > b.depth; });
    std::vector<SDL_Vertex> verts;
    verts.reserve(list.size() * 3);
    for (const auto& t : list) {
        float x0, y0, x1, y1, x2, y2;
        if (!project(t.a, x0, y0) || !project(t.b, x1, y1) ||
            !project(t.c, x2, y2)) continue;
        verts.push_back({{x0, y0}, t.col, {0, 0}});
        verts.push_back({{x1, y1}, t.col, {0, 0}});
        verts.push_back({{x2, y2}, t.col, {0, 0}});
    }
    if (!verts.empty())
        SDL_RenderGeometry(r, nullptr, verts.data(),
                           (int)verts.size(), nullptr, 0);
}
