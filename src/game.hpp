#pragma once
#include <cmath>
#include <cstdlib>
#include "render_game.hpp"

class Game {
public:
    GameData d;

    Game() { initWorld(); }

    void initWorld() {
        d.shops = {
            {"СТАРЫЙ БАРХАТ", "ПЛАЩ UNDERPAW", "ЖЕЛЕЗНЫЙ ШОВ", 270, 255, false},
            {"ТЁМНЫЙ АРХИВ", "САПОГИ 0-23 TABI", "БАРОН ФЕЙК", 640, 255, false},
            {"СИГАРНЫЙ БУНКЕР", "АРХИВ ДОНА", "ДОН КОРД", 1020, 255, false}
        };
        d.cars = {
            {100, 280, 210.0f, {150, 45, 45, 255}},
            {900, 445, -240.0f, {45, 110, 75, 255}}
        };
    }

    void startNewGame() {
        initWorld();
        d.act = 1; d.hp = 100; d.cash = 0; d.wanted = 0;
        d.hasCoat = false; d.hasBoots = false;
        d.showWardrobe = false; d.paused = false; d.menuHelp = false;
        d.px = 140; d.py = 490;
        say({
            "СТИЧ-КРИК. НОЧЬ. ТЫ ПРИБЫЛ ЗА АРХИВНЫМ ШМОТОМ.",
            "ЦЕЛЬ: ПОДОЙДИ К 'СТАРЫЙ БАРХАТ' И ЖМИ [E]."
        }, State::STREET);
    }

    void say(const std::vector<std::string>& lines, State next) {
        d.dlgLines = lines; d.dlgIdx = 0;
        d.nextAfterDlg = next; d.st = State::DIALOG;
    }

    void shootAt(int tx, int ty) {
        if (d.st != State::BOSS || d.paused || d.showWardrobe) return;
        float sx = d.px + 30, sy = d.py + 30;
        float ang = std::atan2(ty - sy, tx - sx);
        d.bullets.push_back({sx, sy, std::cos(ang) * 650,
                             std::sin(ang) * 650, true});
        if (d.act == 3) {
            d.bullets.push_back({sx - 20, sy + 25,
                std::cos(ang) * 600, std::sin(ang) * 600, true});
        }
    }

    void openSafe() {
        d.safeInput = "";
        int code = 1000 + (std::rand() % 8999);
        d.safeSecret = std::to_string(code);
        d.safeHint = "ПЕРВАЯ ЦИФРА: " +
                     std::string(1, d.safeSecret[0]);
        d.st = State::SAFE;
    }

    void handleMenuKey(SDL_Keycode k) {
        if (d.menuHelp) {
            if (k == SDLK_ESCAPE || k == SDLK_RETURN || k == SDLK_SPACE)
                d.menuHelp = false;
            return;
        }
        int maxOpt = d.paused ? 4 : 3;
        if (k == SDLK_w || k == SDLK_UP)
            d.menuIdx = (d.menuIdx + maxOpt - 1) % maxOpt;
        else if (k == SDLK_s || k == SDLK_DOWN)
            d.menuIdx = (d.menuIdx + 1) % maxOpt;
        else if (k == SDLK_ESCAPE && d.paused)
            d.paused = false;
        else if (k == SDLK_RETURN || k == SDLK_SPACE) {
            if (!d.paused) {
                if (d.menuIdx == 0) startNewGame();
                else if (d.menuIdx == 1) d.menuHelp = true;
                else d.quitReq = true;
            } else {
                if (d.menuIdx == 0) d.paused = false;
                else if (d.menuIdx == 1) startNewGame();
                else if (d.menuIdx == 2) d.menuHelp = true;
                else d.quitReq = true;
            }
        }
    }

    void onKey(SDL_Keycode k) {
        if (d.st == State::TITLE || d.paused) {
            handleMenuKey(k);
            return;
        }
        if (k == SDLK_ESCAPE) {
            if (d.showWardrobe) d.showWardrobe = false;
            else { d.paused = true; d.menuIdx = 0; d.menuHelp = false; }
            return;
        }
        if (k == SDLK_TAB) {
            d.showWardrobe = !d.showWardrobe;
            return;
        }
        if (d.showWardrobe) {
            if (k == SDLK_h && d.cash >= 200 && d.hp < 100) {
                d.cash -= 200; d.hp = 100;
            }
            return;
        }
        if (d.st == State::DIALOG &&
           (k == SDLK_SPACE || k == SDLK_RETURN)) {
            if (++d.dlgIdx >= (int)d.dlgLines.size())
                d.st = d.nextAfterDlg;
        } else if (d.st == State::STREET && k == SDLK_e) {
            int t = d.act - 1;
            if (t >= 0 && t < (int)d.shops.size()) {
                float dx = d.px - d.shops[t].x;
                float dy = d.py - d.shops[t].y;
                if (dx * dx + dy * dy < 16000) {
                    d.curShop = t; d.lpCursor = 0.0f;
                    d.st = State::LOCKPICK;
                }
            }
        } else if (d.st == State::LOCKPICK && k == SDLK_SPACE) {
            if (d.lpCursor > 0.38f && d.lpCursor < 0.62f) {
                d.px = 240; d.py = 520;
                d.st = State::INTERIOR;
            } else d.lpCursor = 0.0f;
        } else if (d.st == State::INTERIOR && k == SDLK_e) {
            if (d.px > 860 && d.py < 340) openSafe();
        } else if (d.st == State::SAFE) {
            handleSafeKey(k);
        } else if (d.st == State::BOSS && k == SDLK_SPACE) {
            shootAt(d.mouseX, d.mouseY);
        }
    }

    void handleSafeKey(SDL_Keycode k) {
        if (k >= SDLK_0 && k <= SDLK_9 && d.safeInput.size() < 4) {
            d.safeInput += char('0' + (k - SDLK_0));
        } else if (k == SDLK_BACKSPACE && !d.safeInput.empty()) {
            d.safeInput.pop_back();
        } else if (k == SDLK_RETURN && d.safeInput.size() == 4) {
            if (d.safeInput == d.safeSecret) {
                d.bossName = d.shops[d.curShop].bossName;
                d.bossHp = d.bossMaxHp = 120 + d.act * 40;
                d.bx = 960; d.by = 360; d.px = 240; d.py = 360;
                d.bullets.clear(); d.st = State::BOSS;
            } else {
                int hit = 0;
                for (int i = 0; i < 4; ++i)
                    if (d.safeInput[i] == d.safeSecret[i]) hit++;
                d.safeHint = "СОВПАЛО ПОЗИЦИЙ: " + std::to_string(hit);
                d.safeInput = "";
            }
        }
    }

    void finishAct() {
        d.shops[d.curShop].robbed = true;
        d.cash += 600 * d.act;
        d.wanted = d.act;
        d.px = 240; d.py = 500;
        if (d.act == 1) {
            d.hasCoat = true; d.act = 2;
            say({
                "ТЫ ЗАБРАЛ ПЛАЩ UNDERPAW (+СКОРОСТЬ)! СМ. [TAB]",
                "ДОН КОРД: ХОРОШ, КОТ. ТЕПЕРЬ ТЫ НА МЕНЯ ПАШЕШЬ.",
                "ДОН КОРД: ОБНЕСИ 'ТЁМНЫЙ АРХИВ' ПО ЦЕНТРУ УЛИЦЫ."
            }, State::STREET);
        } else if (d.act == 2) {
            d.hasBoots = true; d.act = 3;
            say({
                "САПОГИ 0-23 TABI ПОЛУЧЕНЫ (+БРОНЯ)!",
                "САЙЛАС: САЛЮТ! ДОН КОРД ХОЧЕТ НАС КИНУТЬ.",
                "САЙЛАС: БЕРЁМ ЕГО 'СИГАРНЫЙ БУНКЕР' ВДВОЁМ!"
            }, State::STREET);
        } else {
            d.menuIdx = 0;
            say({
                "ДОН КОРД ПОВЕРЖЕН! ВЕСЬ АРХИВ СТИЧ-КРИК ТВОЙ.",
                "CAESAR REVERSE // ПОБЕДА! НАЖМИ [ПРОБЕЛ]."
            }, State::TITLE);
        }
    }

    void update(float dt, const Uint8* keys) {
        if (d.paused || d.showWardrobe) return;
        d.timeSec += dt;
        if (d.dashCd > 0) d.dashCd -= dt;

        for (auto& c : d.cars) {
            c.x += c.spd * dt;
            if (c.spd > 0 && c.x > 1350) c.x = -120;
            if (c.spd < 0 && c.x < -140) c.x = 1320;
            if (d.st == State::STREET &&
                std::abs(d.px - c.x - 40) < 55 &&
                std::abs(d.py - c.y - 10) < 35) {
                d.hp -= 10; d.py += (c.spd > 0) ? -45 : 45;
            }
        }
        if (d.st == State::TITLE) return;

        d.copX += d.copDir * 110.0f * dt;
        if (d.copX > 1100) d.copDir = -1.0f;
        if (d.copX < 180) d.copDir = 1.0f;

        if (d.st == State::STREET || d.st == State::INTERIOR ||
            d.st == State::BOSS) {
            float vx = 0, vy = 0;
            float spd = d.hasCoat ? 295.0f : 230.0f;
            if (keys[SDL_SCANCODE_LSHIFT] && d.dashCd <= 0) {
                spd *= 2.4f; d.dashCd = 0.6f;
            }
            if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) vy -= spd;
            if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) vy += spd;
            if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) {
                vx -= spd; d.flip = true;
            }
            if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) {
                vx += spd; d.flip = false;
            }
            d.moving = (vx != 0 || vy != 0);
            d.px += vx * dt; d.py += vy * dt;
            if (d.px < 130) d.px = 130;
            if (d.px > 1100) d.px = 1100;
            if (d.py < 130) d.py = 130;
            if (d.py > 610) d.py = 610;
        }
        if (d.st == State::LOCKPICK) {
            d.lpCursor += d.lpDir * dt;
            if (d.lpCursor > 1.0f) { d.lpCursor = 1.0f; d.lpDir = -1.7f; }
            if (d.lpCursor < 0.0f) { d.lpCursor = 0.0f; d.lpDir = 1.7f; }
        }
        if (d.st == State::BOSS) updateBoss(dt);
        if (d.hp <= 0 && d.st != State::DIALOG) {
            d.menuIdx = 0;
            say({"ТЕБЯ ПОТРАТИЛИ В СТИЧ-КРИК. ЖМИ [ПРОБЕЛ]."}, State::TITLE);
        }
    }

    void updateBoss(float dt) {
        d.by = 360 + std::sin(d.timeSec * 2.6f) * 210.0f;
        d.bTimer += dt;
        if (d.bTimer > 0.72f) {
            d.bTimer = 0;
            float ang = std::atan2(d.py - d.by, d.px - d.bx);
            d.bullets.push_back({d.bx, d.by + 20,
                std::cos(ang) * 410.0f, std::sin(ang) * 410.0f, false});
        }
        int dmgTaken = d.hasBoots ? 9 : 15;
        for (auto& b : d.bullets) {
            b.x += b.vx * dt; b.y += b.vy * dt;
            if (b.fromPlayer && std::abs(b.x - d.bx) < 42 &&
                std::abs(b.y - d.by) < 52) {
                d.bossHp -= 16; b.x = -999;
            } else if (!b.fromPlayer && std::abs(b.x - d.px) < 30 &&
                       std::abs(b.y - d.py) < 40) {
                d.hp -= dmgTaken; b.x = -999;
            }
        }
        if (d.bossHp <= 0) finishAct();
    }

    void render(SDL_Renderer* r) { renderScene(r, d); }
};
