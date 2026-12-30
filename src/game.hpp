#pragma once
#include <cmath>
#include <cstdlib>
#include "render_game.hpp"

class Game {
public:
    GameData d;

    Game() { reset(); }

    void reset() {
        d.act = 1; d.hp = 100; d.cash = 0;
        d.px = 180; d.py = 470;
        d.shops = {
            {"OLD VELVET", "UNDERPAW COAT", 420, 220, false},
            {"DARK ARCHIVE", "0-23 TABI BOOTS", 760, 220, false},
            {"CIGAR VAULT", "DON RARE GRAIL", 1040, 440, false}
        };
        say({
            "STITCH CREEK. NIGHT. YOU ARRIVED FOR ARCHIVES.",
            "TARGET 1: RAID OLD VELVET SECOND-HAND."
        }, State::STREET);
    }

    void say(const std::vector<std::string>& lines, State next) {
        d.dlgLines = lines;
        d.dlgIdx = 0;
        d.nextAfterDlg = next;
        d.st = State::DIALOG;
    }

    void openSafe(int idx) {
        d.curShop = idx;
        d.safeInput = "";
        int code = 1000 + (std::rand() % 8999);
        d.safeSecret = std::to_string(code);
        d.safeHint = "FIRST DIGIT IS " +
                     std::string(1, d.safeSecret[0]);
        d.st = State::SAFE;
    }

    void onKey(SDL_Keycode k) {
        if (d.st == State::TITLE && k == SDLK_RETURN) {
            reset();
        } else if (d.st == State::DIALOG &&
                  (k == SDLK_SPACE || k == SDLK_RETURN)) {
            if (++d.dlgIdx >= (int)d.dlgLines.size())
                d.st = d.nextAfterDlg;
        } else if (d.st == State::STREET && k == SDLK_e) {
            int target = d.act - 1;
            if (target >= 0 && target < (int)d.shops.size()) {
                float dx = d.px - d.shops[target].x;
                float dy = d.py - d.shops[target].y;
                if (dx * dx + dy * dy < 11000) {
                    d.curShop = target;
                    d.lpCursor = 0.0f;
                    d.st = State::LOCKPICK;
                }
            }
        } else if (d.st == State::LOCKPICK && k == SDLK_SPACE) {
            if (d.lpCursor > 0.38f && d.lpCursor < 0.62f)
                openSafe(d.curShop);
            else
                d.lpCursor = 0.0f;
        } else if (d.st == State::SAFE) {
            handleSafeKey(k);
        } else if (d.st == State::BOSS && k == SDLK_SPACE) {
            d.bullets.push_back({d.px + 30, d.py + 20, 560, 0, true});
            if (d.act == 3)
                d.bullets.push_back({d.px + 20, d.py + 70, 520, -40, true});
        }
    }

    void handleSafeKey(SDL_Keycode k) {
        if (k >= SDLK_0 && k <= SDLK_9 && d.safeInput.size() < 4) {
            d.safeInput += char('0' + (k - SDLK_0));
        } else if (k == SDLK_BACKSPACE && !d.safeInput.empty()) {
            d.safeInput.pop_back();
        } else if (k == SDLK_RETURN && d.safeInput.size() == 4) {
            if (d.safeInput == d.safeSecret) {
                d.shops[d.curShop].robbed = true;
                d.cash += 500;
                onSafeOpened();
            } else {
                int hit = 0;
                for (int i = 0; i < 4; ++i)
                    if (d.safeInput[i] == d.safeSecret[i]) hit++;
                d.safeHint = "MATCHED POSITIONS: " + std::to_string(hit);
                d.safeInput = "";
            }
        }
    }

    void onSafeOpened() {
        if (d.act == 1) {
            d.act = 2;
            say({
                "DON CORD: NICE COAT, KID. YOU WORK FOR ME NOW.",
                "DON CORD: HIT DARK ARCHIVE AND BRING THE BOOTS."
            }, State::STREET);
        } else if (d.act == 2) {
            d.act = 3;
            say({
                "SILAS: YO CAT! DON CORD IS PLAYING US.",
                "SILAS: LET US ROB HIS CIGAR VAULT TOGETHER!"
            }, State::STREET);
        } else {
            d.bossHp = d.bossMaxHp = 180;
            d.bx = 960; d.by = 360;
            d.px = 260; d.py = 360;
            d.bullets.clear();
            d.st = State::BOSS;
        }
    }

    void update(float dt, const Uint8* keys) {
        d.timeSec += dt;
        if (d.st == State::STREET || d.st == State::BOSS) {
            float vx = 0, vy = 0, spd = 230.0f;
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
            if (d.px < 40) d.px = 40;
            if (d.px > 1180) d.px = 1180;
            if (d.py < 140) d.py = 140;
            if (d.py > 630) d.py = 630;
        }
        if (d.st == State::LOCKPICK) {
            d.lpCursor += d.lpDir * dt;
            if (d.lpCursor > 1.0f) { d.lpCursor = 1.0f; d.lpDir = -1.6f; }
            if (d.lpCursor < 0.0f) { d.lpCursor = 0.0f; d.lpDir = 1.6f; }
        }
        if (d.st == State::BOSS) updateBoss(dt);
    }

    void updateBoss(float dt) {
        d.by = 360 + std::sin(d.timeSec * 2.5f) * 210.0f;
        d.bTimer += dt;
        if (d.bTimer > 0.75f) {
            d.bTimer = 0;
            float ang = std::atan2(d.py - d.by, d.px - d.bx);
            d.bullets.push_back({d.bx, d.by + 20,
                std::cos(ang) * 380.0f, std::sin(ang) * 380.0f, false});
        }
        for (auto& b : d.bullets) {
            b.x += b.vx * dt; b.y += b.vy * dt;
            if (b.fromPlayer && std::abs(b.x - d.bx) < 40 &&
                std::abs(b.y - d.by) < 50) {
                d.bossHp -= 12; b.x = -999;
            } else if (!b.fromPlayer && std::abs(b.x - d.px) < 30 &&
                       std::abs(b.y - d.py) < 40) {
                d.hp -= 15; b.x = -999;
            }
        }
        if (d.hp <= 0) {
            say({"YOU GOT WASTED BY DON CORD."}, State::TITLE);
        } else if (d.bossHp <= 0) {
            d.cash += 2500;
            say({
                "DON CORD DEFEATED! STITCH CREEK IS YOURS.",
                "CAESAR REVERSE // MISSION COMPLETE!"
            }, State::TITLE);
        }
    }

    void render(SDL_Renderer* r) { renderScene(r, d); }
};
