#pragma once
#include "render_game.hpp"

class Game {
public:
    GameData d;

    Game() { initWorld(); }

    void initWorld() {
        d.bldgs = {
            {BldgType::SHOP, "СТАРЫЙ БАРХАТ", "ЖЕЛЕЗНЫЙ ШОВ", 440, 620, 230, 160, 180, 1, false},
            {BldgType::SALOON, "КОСТЯНОЙ ТОМАГАВК", "", 1150, 620, 260, 175, 190, 0, false},
            {BldgType::CASINO, "ЗОЛОТОЙ ЧЕРЕП", "", 2050, 620, 270, 180, 190, 0, false},
            {BldgType::SHOP, "ТЁМНЫЙ АРХИВ", "БАРОН ФЕЙК", 1200, 1320, 230, 160, 180, 2, false},
            {BldgType::POLICE, "УЧАСТОК ШЕРИФА", "", 2100, 1320, 250, 170, 180, 0, false},
            {BldgType::SHOP, "СКЛАД КОНФИСКАТА", "СЕРЖАНТ КАЙ", 2850, 1320, 230, 160, 180, 0, false},
            {BldgType::DON_OFFICE, "ОСОБНЯК ДОНА КОРДА", "ДОН КОРД", 1200, 2020, 310, 200, 220, 3, false}
        };
        d.fires = {{680, 410}, {1520, 1110}, {2420, 410}};
        d.bums = {
            {720, 410, "БОМЖ: ЖМИ [F] У ДВЕРЕЙ И СЕЙФА, ВЗЛОМ НА [ПРОБЕЛ]!"},
            {1560, 1110, "БОМЖ: В КАЗИНО ПОБЕДА НА 4, 5 И 6. УДАЧИ, КОТ!"},
            {2460, 410, "БОМЖ: НА ВОСТОКЕ ЕСТЬ СКЛАД С КРУТОЙ ШЛЯПОЙ!"}
        };
        d.cops = {{900, 440, 120}, {1900, 1140, -130}, {1300, 1840, 140}};
        d.cars = {
            {200, 415, 240, {175, 50, 50, 255}}, {2800, 485, -260, {50, 135, 85, 255}},
            {400, 1115, 230, {210, 140, 40, 255}}, {2600, 1885, -250, {70, 110, 180, 255}}
        };
        d.cam.pos = {440, 190, 80}; d.cam.yaw = 0.0f;
    }

    void startNewGame() {
        initWorld(); d.act = 1; d.hp = 100; d.cash = 150; d.wanted = 0;
        d.hasCoat = d.hasBoots = d.hasHat = false;
        d.showWardrobe = d.paused = d.menuHelp = false;
        d.px = 440; d.pz = 340;
        say({"СТИЧ-КРИК 3D. КАМЕРА ЗА СПИНОЙ [Q/E - ПОВОРОТ].",
             "ПОДОЙДИ К 'СТАРЫЙ БАРХАТ' И ЖМИ [F] ДЛЯ ВЗЛОМА!"}, State::STREET);
    }

    void say(const std::vector<std::string>& l, State nxt) {
        d.dlgLines = l; d.dlgIdx = 0; d.nextAfterDlg = nxt; d.st = State::DIALOG;
    }

    void shootAt(int tx, int ty) {
        (void)ty;
        if (d.st != State::BOSS || d.paused || d.showWardrobe) return;
        float aimX = (tx - 640) * 0.6f, a = std::atan2(d.bz - d.pz, aimX - d.px);
        d.bullets.push_back({d.px, 34, d.pz + 20, std::cos(a)*620, std::sin(a)*620, true});
    }

    void onKey(SDL_Keycode k) {
        if (d.st == State::TITLE || d.paused) {
            if (d.menuHelp) { d.menuHelp = false; return; }
            int opt = d.paused ? 4 : 3;
            if (k == SDLK_w || k == SDLK_UP) d.menuIdx = (d.menuIdx + opt - 1) % opt;
            else if (k == SDLK_s || k == SDLK_DOWN) d.menuIdx = (d.menuIdx + 1) % opt;
            else if (k == SDLK_ESCAPE && d.paused) d.paused = false;
            else if (k == SDLK_RETURN || k == SDLK_SPACE) {
                int idx = d.paused ? d.menuIdx : d.menuIdx + 1;
                if (idx == 0) d.paused = false;
                else if (idx == 1) startNewGame();
                else if (idx == 2) d.menuHelp = true;
                else d.quitReq = true;
            }
            return;
        }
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
        } else if (d.st == State::STREET && k == SDLK_f) {
            for (const auto& bm : d.bums)
                if (std::hypot(d.px - bm.x, d.pz - bm.z) < 110) { say({bm.tip}, State::STREET); return; }
            for (int i = 0; i < (int)d.bldgs.size(); ++i) {
                const auto& b = d.bldgs[i];
                if (b.robbed || (b.actReq > 0 && b.actReq != d.act)) continue;
                if (std::hypot(d.px - b.x, d.pz - (b.z - b.d*0.5f)) < 140) {
                    d.curBldg = i;
                    if (b.type == BldgType::CASINO) d.st = State::CASINO;
                    else if (b.type == BldgType::SALOON) d.st = State::SALOON;
                    else if (b.type == BldgType::POLICE) say({"ШЕРИФ: ПРОВАЛИВАЙ, КОТ!"}, State::STREET);
                    else { d.lpCursor = 0.0f; d.st = State::LOCKPICK; }
                    return;
                }
            }
        } else if (d.st == State::LOCKPICK && k == SDLK_SPACE) {
            if (d.lpCursor > 0.38f && d.lpCursor < 0.62f) {
                d.px = 0; d.pz = 40; d.cam.yaw = 0; d.st = State::INTERIOR;
            } else d.lpCursor = 0.0f;
        } else if (d.st == State::INTERIOR && k == SDLK_f && d.pz > 230) {
            d.safePins = 0; d.safeCur = 0.0f; d.safeDir = 1.9f; d.st = State::SAFE;
        } else if (d.st == State::SAFE && k == SDLK_SPACE) {
            if (d.safeCur > 0.36f && d.safeCur < 0.64f && ++d.safePins >= 3) {
                d.bossName = d.bldgs[d.curBldg].bossName;
                d.bossHp = d.bossMaxHp = 120 + d.act * 45;
                d.bx = 0; d.bz = 310; d.px = 0; d.pz = 40; d.bullets.clear(); d.st = State::BOSS;
            } else d.safeCur = 0.0f;
        } else if (d.st == State::CASINO && k == SDLK_SPACE && d.cash >= 100) {
            d.cash -= 100; d.lastRoll = 1 + std::rand() % 6;
            if (d.lastRoll >= 4) { d.cash += 250; d.casinoMsg = "ПОБЕДА! +$250 [SPACE]"; }
            else d.casinoMsg = "ПРОИГРЫШ! ЕЩЁ РАЗ [SPACE]";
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
            if (d.st == State::STREET && std::abs(d.px-c.x) < 65 && std::abs(d.pz-c.z) < 35) { d.hp -= 12; d.pz -= 55; }
        }
        if (d.st == State::TITLE) return;
        if (keys[SDL_SCANCODE_Q]) d.cam.yaw -= 1.8f * dt;
        if (keys[SDL_SCANCODE_E]) d.cam.yaw += 1.8f * dt;
        if (d.st == State::STREET || d.st == State::INTERIOR || d.st == State::BOSS) {
            float fwd = 0, str = 0, spd = d.hasCoat ? 330.0f : 260.0f;
            if (keys[SDL_SCANCODE_LSHIFT] && d.dashCd <= 0) { spd *= 2.3f; d.dashCd = 0.6f; }
            if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) fwd += spd;
            if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) fwd -= spd;
            if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) str -= spd;
            if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) str += spd;
            d.moving = (fwd != 0 || str != 0);
            float cs = std::cos(d.cam.yaw), sn = std::sin(d.cam.yaw);
            d.px = std::clamp(d.px + (fwd*sn + str*cs)*dt, (d.st==State::STREET)?80.0f:-360.0f, (d.st==State::STREET)?3100.0f:360.0f);
            d.pz = std::clamp(d.pz + (fwd*cs - str*sn)*dt, (d.st==State::STREET)?80.0f:-120.0f, (d.st==State::STREET)?2300.0f:360.0f);
            d.cam.pos = {d.px - std::sin(d.cam.yaw)*240.0f, 175.0f, d.pz - std::cos(d.cam.yaw)*240.0f};
        }
        if (d.st == State::LOCKPICK) { d.lpCursor += d.lpDir * dt; if (d.lpCursor > 1 || d.lpCursor < 0) d.lpDir = -d.lpDir; }
        if (d.st == State::SAFE) { d.safeCur += d.safeDir * dt; if (d.safeCur > 1 || d.safeCur < 0) d.safeDir = -d.safeDir; }
        if (d.st == State::BOSS) {
            d.bx = std::sin(d.timeSec * 2.4f) * 220.0f; d.bTimer += dt;
            if (d.bTimer > 0.75f) {
                d.bTimer = 0; float a = std::atan2(d.pz - d.bz, d.px - d.bx);
                d.bullets.push_back({d.bx, 34, d.bz, std::cos(a)*390, std::sin(a)*390, false});
            }
            int out = d.hasHat ? 24 : 16, in = d.hasBoots ? 9 : 15;
            for (auto& b : d.bullets) {
                b.x += b.vx * dt; b.z += b.vz * dt;
                if (b.fromPlayer && std::hypot(b.x-d.bx, b.z-d.bz) < 42) { d.bossHp -= out; b.z = 9999; }
                else if (!b.fromPlayer && std::hypot(b.x-d.px, b.z-d.pz) < 32) { d.hp -= in; b.z = 9999; }
            }
            if (d.bossHp <= 0) {
                auto& bl = d.bldgs[d.curBldg]; bl.robbed = true; d.cash += 650;
                d.px = bl.x; d.pz = bl.z - bl.d * 0.5f - 60;
                if (bl.actReq == 0) { d.hasHat = true; say({"ШЛЯПА 'ТОМАГАВК' ТВОЯ!"}, State::STREET); }
                else if (d.act == 1) { d.hasCoat = true; d.act = 2; say({"ПЛАЩ UNDERPAW ТВОЙ! ДАЛЬШЕ - ТЁМНЫЙ АРХИВ."}, State::STREET); }
                else if (d.act == 2) { d.hasBoots = true; d.act = 3; say({"САПОГИ TABI ТВОИ! ШТУРМУЕМ ОСОБНЯК ДОНА!"}, State::STREET); }
                else { d.menuIdx = 0; say({"ДОН КОРД ПОВЕРЖЕН! ПОБЕДА В 3D v1.0!"}, State::TITLE); }
            }
        }
        if (d.hp <= 0 && d.st != State::DIALOG) { d.menuIdx = 0; say({"ТЕБЯ ПОТРАТИЛИ. ЖМИ [ПРОБЕЛ]."}, State::TITLE); }
    }

    void render(SDL_Renderer* r) { renderScene(r, d); }
};
