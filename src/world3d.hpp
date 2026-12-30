#pragma once
#include <vector>
#include <string>
#include "math3d.hpp"

enum class BldgType { SHOP, SALOON, CASINO, POLICE, DON_OFFICE };

struct Building3D {
    BldgType type;
    std::string name, bossName;
    float x, z, w, h, d;
    int actReq;
    bool robbed;
};

struct Car3D { float x, z, vx; SDL_Color col; };
struct Bum3D { float x, z; std::string tip; };
struct Cop3D { float x, z, vx; };

namespace World3D {

inline void buildCat3D(std::vector<Tri3D>& t, const Cam3D& cam,
                       float x, float y, float z, float timeSec,
                       bool moving, bool hasCoat, bool hasBoots, bool hasHat) {
    float ph = timeSec * 14.0f;
    float w = moving ? std::sin(ph) * 7.5f : 0.0f;
    float bob = moving ? std::abs(std::cos(ph)) * 3.0f : 0.0f;
    float flair = moving ? (6.0f + std::sin(ph * 2.0f) * 2.5f) : 1.5f;

    SDL_Color fur = {20, 20, 26, 255};
    SDL_Color coat = hasCoat ? SDL_Color{52, 56, 72, 255}
                             : SDL_Color{38, 42, 54, 255};
    SDL_Color lapel = {88, 94, 114, 255};
    SDL_Color boot = hasBoots ? SDL_Color{170, 55, 35, 255}
                              : SDL_Color{24, 24, 30, 255};
    SDL_Color hat = hasHat ? SDL_Color{42, 26, 20, 255}
                           : SDL_Color{76, 46, 30, 255};

    // Контактная тень
    pushBox(t, {x, y + 1, z}, {30, 2, 30}, {6, 5, 10, 185}, cam);

    // Хвост кота (плавно покачивается за спиной)
    float tailX = std::sin(timeSec * 6.0f) * 5.0f;
    pushBox(t, {x + tailX * 0.5f, y + 20, z - 12 - flair * 0.4f},
            {4, 4, 14}, fur, cam);
    pushBox(t, {x + tailX, y + 25, z - 18 - flair * 0.5f},
            {4, 8, 5}, fur, cam);

    // Ноги и сапоги (меняют цвет на Tabi после 2-го акта)
    pushBox(t, {x - 6, y + 9, z + w}, {7, 18, 9}, boot, cam);
    pushBox(t, {x + 6, y + 9, z - w}, {7, 18, 9}, boot, cam);

    // Верх пальто UNDERPAW + плечи
    float by = y + 34 + bob;
    pushBox(t, {x, by, z}, {25, 22, 15}, coat, cam);
    pushBox(t, {x - 14, by + 3, z}, {6, 14, 13}, coat, cam);
    pushBox(t, {x + 14, by + 3, z}, {6, 14, 13}, coat, cam);

    // Анимированные развевающиеся полы плаща (левая и правая)
    float hemY = y + 18 + bob;
    float hemZ = z - 3 - flair;
    pushBox(t, {x - 7, hemY, hemZ + w * 0.25f}, {12, 16, 4}, coat, cam);
    pushBox(t, {x + 7, hemY, hemZ - w * 0.25f}, {12, 16, 4}, coat, cam);

    // Фирменный оранжевый патч Caesar Reverse на спине плаща
    pushBox(t, {x, by + 1, z - 8.2f}, {10, 8, 1.5f}, UI::COL_ORANGE, cam);
    // Высокий воротник
    pushBox(t, {x, by + 13, z - 2}, {22, 7, 16}, lapel, cam);

    // 3D-оружие: портновский клинок в правой лапе и ножны на поясе
    pushBox(t, {x + 15, by - 5 + w * 0.3f, z + 6},
            {3, 4, 22}, {210, 215, 225, 255}, cam);
    pushBox(t, {x + 15, by - 5 + w * 0.3f, z - 4},
            {5, 6, 4}, UI::COL_ORANGE, cam);

    // Голова и острые кошачьи уши
    float hy = by + 22;
    pushBox(t, {x, hy, z}, {18, 16, 18}, fur, cam);
    pushBox(t, {x - 6, hy + 10, z}, {4, 6, 4}, fur, cam);
    pushBox(t, {x + 6, hy + 10, z}, {4, 6, 4}, fur, cam);

    // Ковбойская шляпа с полями и оранжевой лентой
    pushBox(t, {x, hy + 8, z}, {34, 2.5f, 34}, hat, cam);
    pushBox(t, {x - 16, hy + 10, z}, {3, 3, 28}, hat, cam);
    pushBox(t, {x + 16, hy + 10, z}, {3, 3, 28}, hat, cam);
    pushBox(t, {x, hy + 13, z}, {20, 8, 20}, hat, cam);
    pushBox(t, {x, hy + 10, z}, {21, 2, 21}, UI::COL_ORANGE, cam);
}

inline void buildNpc3D(std::vector<Tri3D>& t, const Cam3D& cam,
                       float x, float y, float z, float timeSec,
                       int kind, float scale = 1.0f) {
    // kind: 1=Дон Корд, 2=Сайлас, 3=Коп, 4=Бомж
    SDL_Color body = {135, 24, 34, 255}, head = {215, 175, 140, 255};
    SDL_Color hat  = {68, 44, 32, 255};
    float bw = 30.0f * scale;
    if (kind == 2) { body = {38,42,52,255}; hat = {238,240,246,255}; bw = 24*scale; }
    if (kind == 3) { body = {34,62,120,255}; hat = {26,48,96,255}; bw = 26*scale; }
    if (kind == 4) { body = {82,64,48,255}; hat = {95,45,25,255}; bw = 25*scale; }

    pushBox(t, {x, y + 1, z}, {28*scale, 2, 28*scale}, {6, 5, 10, 180}, cam);
    pushBox(t, {x - 6*scale, y + 10*scale, z}, {8*scale, 20*scale, 9*scale}, {22,22,28,255}, cam);
    pushBox(t, {x + 6*scale, y + 10*scale, z}, {8*scale, 20*scale, 9*scale}, {22,22,28,255}, cam);
    pushBox(t, {x, y + 32*scale, z}, {bw, 28*scale, 16*scale}, body, cam);

    float hy = y + 54*scale;
    pushBox(t, {x, hy, z}, {18*scale, 17*scale, 18*scale}, head, cam);
    if (kind != 2)
        pushBox(t, {x, hy + 9*scale, z}, {32*scale, 3*scale, 32*scale}, hat, cam);
    pushBox(t, {x, hy + 14*scale, z}, {20*scale, 8*scale, 20*scale}, hat, cam);

    // Сигара и 3D-револьвер у Дона Корда / Копа
    if (kind == 1 || kind == 3) {
        pushBox(t, {x - 16*scale, y + 30*scale, z - 12*scale},
                {4*scale, 5*scale, 18*scale}, {30, 32, 38, 255}, cam);
    }
    if (kind == 1) {
        float smoke = std::fmod(timeSec * 18.0f, 16.0f);
        pushBox(t, {x + 8*scale, hy - 2*scale, z - 12*scale},
                {3*scale, 3*scale, 10*scale}, UI::COL_ORANGE, cam);
        pushBox(t, {x + 9*scale, hy + smoke, z - 14*scale},
                {4*scale, 4*scale, 4*scale}, {210, 210, 220, 140}, cam);
    }
}

inline void buildCar3D(std::vector<Tri3D>& t, const Cam3D& cam, const Car3D& c) {
    pushBox(t, {c.x, 14, c.z}, {112, 18, 54}, c.col, cam);
    SDL_Color roof = {(uint8_t)std::min(255, c.col.r + 35),
                      (uint8_t)std::min(255, c.col.g + 35),
                      (uint8_t)std::min(255, c.col.b + 35), 255};
    pushBox(t, {c.x - 6, 28, c.z}, {58, 14, 46}, roof, cam);
    for (float wx : {-34.0f, 34.0f})
        for (float wz : {-27.0f, 27.0f})
            pushBox(t, {c.x + wx, 8, c.z + wz}, {18, 16, 6}, {16, 16, 20, 255}, cam);
    float fx = (c.vx >= 0) ? (c.x + 57) : (c.x - 57);
    pushBox(t, {fx, 14, c.z - 16}, {3, 6, 8}, {255, 220, 110, 255}, cam);
    pushBox(t, {fx, 14, c.z + 16}, {3, 6, 8}, {255, 220, 110, 255}, cam);
}

inline void buildBuilding3D(std::vector<Tri3D>& t, const Cam3D& cam,
                            const Building3D& b, bool isTarget) {
    SDL_Color neon = b.robbed ? UI::COL_DIM : (isTarget ? UI::COL_ORANGE : UI::COL_CYAN);
    if (b.type == BldgType::POLICE) neon = {65, 130, 240, 255};
    if (b.type == BldgType::CASINO) neon = {240, 190, 45, 255};
    if (b.type == BldgType::DON_OFFICE) neon = UI::COL_RED;

    SDL_Color wall = (b.type == BldgType::DON_OFFICE)
                     ? SDL_Color{58, 22, 26, 255} : SDL_Color{52, 42, 44, 255};
    pushBox(t, {b.x, b.h * 0.5f, b.z}, {b.w, b.h, b.d}, wall, cam);
    pushBox(t, {b.x, b.h + 10, b.z}, {b.w + 18, 20, b.d + 18}, {28, 22, 26, 255}, cam);
    if (b.type == BldgType::SALOON || b.type == BldgType::CASINO)
        pushBox(t, {b.x, b.h + 32, b.z - b.d * 0.45f}, {b.w * 0.75f, 26, 14}, {44, 30, 24, 255}, cam);

    float frontZ = b.z - b.d * 0.5f - 2.0f;
    pushBox(t, {b.x, b.h - 16, frontZ}, {b.w * 0.7f, 16, 4}, neon, cam);
    pushBox(t, {b.x, 26, frontZ}, {36, 52, 4}, {16, 14, 20, 255}, cam);
    if (!b.robbed) {
        pushBox(t, {b.x - b.w * 0.28f, 32, frontZ}, {44, 30, 4}, neon, cam);
        pushBox(t, {b.x + b.w * 0.28f, 32, frontZ}, {44, 30, 4}, neon, cam);
    }
}

} // namespace World3D
