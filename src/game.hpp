#pragma once
#include "game_logic.hpp"

class Game {
public:
    GameData d;

    Game() { Logic::initWorld(d); }

    void startNewGame() {
        Logic::initWorld(d);
        d.act = 1; d.hp = 100; d.cash = 150; d.wanted = 0;
        d.hasCoat = d.hasBoots = d.hasHat = false;
        d.showWardrobe = d.paused = d.menuHelp = false;
        d.px = 380; d.py = 560;
        Logic::say(d, {
            "СТИЧ-КРИК. БОЛЬШОЙ НОЧНОЙ ГОРОД ФРОНТИРА.",
            "НА СЕВЕРО-ЗАПАДЕ СЕКОНД 'СТАРЫЙ БАРХАТ' [E].",
            "ЗАГЛЯДЫВАЙ В САЛУН, КАЗИНО И ГОВОРИ С БРОДЯГАМИ!"
        }, State::STREET);
    }

    void shootAt(int tx, int ty) {
        if (d.st != State::BOSS || d.paused || d.showWardrobe) return;
        float sx = d.px + 30, sy = d.py + 30;
        float ang = std::atan2(ty - sy, tx - sx);
        d.bullets.push_back({sx, sy, std::cos(ang)*660, std::sin(ang)*660, true});
        if (d.act == 3)
            d.bullets.push_back({sx-20, sy+25, std::cos(ang)*610, std::sin(ang)*610, true});
    }

    void handleMenuKey(SDL_Keycode k) {
        if (d.menuHelp) {
            if (k == SDLK_ESCAPE || k == SDLK_RETURN || k == SDLK_SPACE)
                d.menuHelp = false;
            return;
        }
        int opt = d.paused ? 4 : 3;
        if (k == SDLK_w || k == SDLK_UP) d.menuIdx = (d.menuIdx + opt - 1) % opt;
        else if (k == SDLK_s || k == SDLK_DOWN) d.menuIdx = (d.menuIdx + 1) % opt;
        else if (k == SDLK_ESCAPE && d.paused) d.paused = false;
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
        if (d.st == State::TITLE || d.paused) { handleMenuKey(k); return; }
        if (k == SDLK_ESCAPE) {
            if (d.showWardrobe) d.showWardrobe = false;
            else if (d.st == State::CASINO || d.st == State::SALOON) d.st = State::STREET;
            else { d.paused = true; d.menuIdx = 0; d.menuHelp = false; }
            return;
        }
        if (k == SDLK_TAB) { d.showWardrobe = !d.showWardrobe; return; }
        if (d.showWardrobe) {
            if (k == SDLK_h && d.cash >= 200 && d.hp < 100) { d.cash -= 200; d.hp = 100; }
            return;
        }
        if (d.st == State::DIALOG && (k == SDLK_SPACE || k == SDLK_RETURN)) {
            if (++d.dlgIdx >= (int)d.dlgLines.size()) d.st = d.nextAfterDlg;
        } else if (d.st == State::STREET && k == SDLK_e) Logic::interactStreet(d);
        else if (d.st == State::LOCKPICK && k == SDLK_SPACE) {
            if (d.lpCursor > 0.38f && d.lpCursor < 0.62f) {
                d.px = 240; d.py = 520; d.st = State::INTERIOR;
            } else d.lpCursor = 0.0f;
        } else if (d.st == State::INTERIOR && k == SDLK_e && d.px > 860 && d.py < 340) {
            d.safeInput = ""; d.safeSecret = std::to_string(1000 + std::rand() % 8999);
            d.safeHint = "ПЕРВАЯ ЦИФРА: " + std::string(1, d.safeSecret[0]);
            d.st = State::SAFE;
        } else if (d.st == State::SAFE) Logic::handleSafeKey(d, k);
        else if (d.st == State::CASINO && k == SDLK_SPACE && d.cash >= 100) {
            d.cash -= 100; d.lastRoll = 1 + std::rand() % 6;
            if (d.lastRoll >= 4) { d.cash += 250; d.casinoMsg = "ПОБЕДА! +$250 [SPACE]"; }
            else d.casinoMsg = "ПРОИГРЫШ! ЕЩЁ РАЗ? [SPACE]";
        } else if (d.st == State::SALOON) {
            if (k == SDLK_1 && d.cash >= 100) { d.cash -= 100; d.hp = std::min(100, d.hp+50); }
            if (k == SDLK_2 && d.cash >= 250) { d.cash -= 250; d.wanted = 0; }
        } else if (d.st == State::BOSS && k == SDLK_SPACE) shootAt(d.mouseX, d.mouseY);
    }

    void update(float dt, const Uint8* keys) {
        if (d.paused || d.showWardrobe) return;
        d.timeSec += dt;
        if (d.dashCd > 0) d.dashCd -= dt;
        for (auto& c : d.cars) {
            c.x += c.vx * dt;
            if (c.vx > 0 && c.x > 3300) c.x = -140;
            if (c.vx < 0 && c.x < -160) c.x = 3280;
            if (d.st == State::STREET && std::abs(d.px-c.x-50) < 60 && std::abs(d.py-c.y-15) < 35) {
                d.hp -= 12; d.py += 50;
            }
        }
        if (d.st == State::TITLE) return;
        for (auto& cp : d.cops) {
            cp.x += cp.vx * dt;
            if (cp.x > 2900 || cp.x < 300) cp.vx = -cp.vx;
            if (d.st == State::STREET && d.wanted > 0 && std::hypot(d.px-cp.x, d.py-cp.y) < 110)
                d.hp -= (int)(18 * dt + 1);
        }
        if (d.st == State::STREET || d.st == State::INTERIOR || d.st == State::BOSS) {
            float vx = 0, vy = 0, spd = d.hasCoat ? 320.0f : 250.0f;
            if (keys[SDL_SCANCODE_LSHIFT] && d.dashCd <= 0) { spd *= 2.4f; d.dashCd = 0.6f; }
            if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) vy -= spd;
            if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) vy += spd;
            if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) { vx -= spd; d.flip = true; }
            if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) { vx += spd; d.flip = false; }
            d.moving = (vx != 0 || vy != 0); d.px += vx * dt; d.py += vy * dt;
            float maxX = (d.st == State::STREET) ? 3120.0f : 1100.0f;
            float maxY = (d.st == State::STREET) ? 2320.0f : 610.0f;
            d.px = std::clamp(d.px, (d.st == State::STREET) ? 60.0f : 130.0f, maxX);
            d.py = std::clamp(d.py, 130.0f, maxY);
            if (d.st == State::STREET) {
                d.camX = std::clamp(d.px - 640.0f, 0.0f, 1920.0f);
                d.camY = std::clamp(d.py - 360.0f, 0.0f, 1680.0f);
            }
        }
        if (d.st == State::LOCKPICK) {
            d.lpCursor += d.lpDir * dt;
            if (d.lpCursor > 1.0f) { d.lpCursor = 1.0f; d.lpDir = -1.7f; }
            if (d.lpCursor < 0.0f) { d.lpCursor = 0.0f; d.lpDir = 1.7f; }
        }
        if (d.st == State::BOSS) updateBoss(dt);
        if (d.hp <= 0 && d.st != State::DIALOG) {
            d.menuIdx = 0; Logic::say(d, {"ТЕБЯ ПОТРАТИЛИ В СТИЧ-КРИК. ЖМИ [ПРОБЕЛ]."}, State::TITLE);
        }
    }

    void updateBoss(float dt) {
        d.by = 360 + std::sin(d.timeSec * 2.6f) * 210.0f; d.bTimer += dt;
        if (d.bTimer > 0.72f) {
            d.bTimer = 0; float ang = std::atan2(d.py - d.by, d.px - d.bx);
            d.bullets.push_back({d.bx, d.by+20, std::cos(ang)*420, std::sin(ang)*420, false});
        }
        int out = d.hasHat ? 24 : 16, in = d.hasBoots ? 9 : 15;
        for (auto& b : d.bullets) {
            b.x += b.vx * dt; b.y += b.vy * dt;
            if (b.fromPlayer && std::abs(b.x-d.bx) < 42 && std::abs(b.y-d.by) < 52) {
                d.bossHp -= out; b.x = -999;
            } else if (!b.fromPlayer && std::abs(b.x-d.px) < 30 && std::abs(b.y-d.py) < 40) {
                d.hp -= in; b.x = -999;
            }
        }
        if (d.bossHp <= 0) Logic::finishBldg(d);
    }

    void render(SDL_Renderer* r) { renderScene(r, d); }
};


        if (d.bossHp <= 0) finishAct();
    }

    void render(SDL_Renderer* r) { renderScene(r, d); }
};
