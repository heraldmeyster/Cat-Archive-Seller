#pragma once
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include "render_game.hpp"

namespace Logic {

inline void initWorld(GameData& d) {
    d.bldgs = {
        {BldgType::SHOP, "СТАРЫЙ БАРХАТ", "ПЛАЩ UNDERPAW",
         "ЖЕЛЕЗНЫЙ ШОВ", 440, 485, 240, 175, 1, false},
        {BldgType::SALOON, "КОСТЯНОЙ ТОМАГАВК", "",
         "", 1150, 485, 270, 185, 0, false},
        {BldgType::CASINO, "ЗОЛОТОЙ ЧЕРЕП", "",
         "", 2050, 485, 280, 190, 0, false},
        {BldgType::SHOP, "ТЁМНЫЙ АРХИВ", "САПОГИ TABI",
         "БАРОН ФЕЙК", 1200, 1185, 240, 175, 2, false},
        {BldgType::POLICE, "УЧАСТОК ШЕРИФА", "",
         "", 2100, 1185, 260, 175, 0, false},
        {BldgType::SHOP, "СКЛАД КОНФИСКАТА", "ШЛЯПА ТОМАГАВК",
         "СЕРЖАНТ КАЙ", 2850, 1185, 240, 175, 0, false},
        {BldgType::DON_OFFICE, "ОСОБНЯК ДОНА КОРДА", "ГРААЛЬ ДОНА",
         "ДОН КОРД", 1200, 1885, 320, 205, 3, false}
    };
    d.fires = {{680, 740}, {1520, 1440}, {2420, 740}};
    d.bums = {
        {720, 740, "БОМЖ: КОД СЕЙФА НАЧИНАЕТСЯ НА ЦИФРУ ИЗ ПОДСКАЗКИ!"},
        {1560, 1440, "БОМЖ: В КАЗИНО ПОБЕДА НА 4, 5 И 6. УДАЧИ, КОТ!"},
        {2460, 740, "БОМЖ: НА ВОСТОКЕ ЕСТЬ СКЛАД С КРУТОЙ ШЛЯПОЙ!"}
    };
    d.cops = {{900, 690, 120, 0}, {1900, 1390, -130, 0}, {1300, 2090, 140, 0}};
    d.cars = {
        {200, 520, 240, 0, true, {175, 50, 50, 255}},
        {2800, 610, -260, 0, true, {50, 135, 85, 255}},
        {400, 1220, 230, 0, true, {210, 140, 40, 255}},
        {2600, 1920, -250, 0, true, {70, 110, 180, 255}}
    };
}

inline void say(GameData& d, const std::vector<std::string>& lines, State nxt) {
    d.dlgLines = lines; d.dlgIdx = 0;
    d.nextAfterDlg = nxt; d.st = State::DIALOG;
}

inline void interactStreet(GameData& d) {
    for (const auto& bm : d.bums)
        if (std::hypot(d.px - bm.x, d.py - bm.y) < 90) {
            say(d, {bm.tip}, State::STREET); return;
        }
    for (int i = 0; i < (int)d.bldgs.size(); ++i) {
        const auto& b = d.bldgs[i];
        if (b.robbed || (b.actReq > 0 && b.actReq != d.act)) continue;
        if (std::hypot(d.px - b.x, d.py - b.y) < 130) {
            d.curBldg = i;
            if (b.type == BldgType::CASINO) { d.lastRoll = 0; d.st = State::CASINO; }
            else if (b.type == BldgType::SALOON) d.st = State::SALOON;
            else if (b.type == BldgType::POLICE)
                say(d, {"ШЕРИФ: ПРОВАЛИВАЙ ОТСЮДА, КОТ, ПОКА ЦЕЛ!"}, State::STREET);
            else { d.lpCursor = 0.0f; d.st = State::LOCKPICK; }
            return;
        }
    }
}

inline void handleSafeKey(GameData& d, SDL_Keycode k) {
    if (k >= SDLK_0 && k <= SDLK_9 && d.safeInput.size() < 4)
        d.safeInput += char('0' + (k - SDLK_0));
    else if (k == SDLK_BACKSPACE && !d.safeInput.empty())
        d.safeInput.pop_back();
    else if (k == SDLK_RETURN && d.safeInput.size() == 4) {
        if (d.safeInput == d.safeSecret) {
            d.bossName = d.bldgs[d.curBldg].bossName;
            d.bossHp = d.bossMaxHp = 120 + d.act * 45;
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

inline void finishBldg(GameData& d) {
    auto& b = d.bldgs[d.curBldg];
    b.robbed = true; d.cash += 650;
    d.wanted = std::min(3, d.wanted + 1);
    d.px = (float)b.x; d.py = (float)(b.y + 40);
    if (b.actReq == 0) {
        d.hasHat = true;
        say(d, {"ШЛЯПА 'ТОМАГАВК' ТВОЯ (+УРОН КЛИНКОВ)!"}, State::STREET);
    } else if (d.act == 1) {
        d.hasCoat = true; d.act = 2;
        say(d, {"ПЛАЩ UNDERPAW ТВОЙ (+СКОРОСТЬ)! СМ. [TAB]",
                "ДОН КОРД: ХОРОШ, КОТ. ТЕПЕРЬ ПАШЕШЬ НА МЕНЯ.",
                "ДОН КОРД: ОБНЕСИ 'ТЁМНЫЙ АРХИВ' В ЦЕНТРЕ!"}, State::STREET);
    } else if (d.act == 2) {
        d.hasBoots = true; d.act = 3;
        say(d, {"САПОГИ 0-23 TABI ПОЛУЧЕНЫ (+БРОНЯ)!",
                "САЙЛАС: ДОН КОРД ХОЧЕТ НАС УБРАТЬ!",
                "САЙЛАС: ШТУРМУЕМ ОСОБНЯК ДОНА НА ЮГЕ!"}, State::STREET);
    } else {
        d.menuIdx = 0;
        say(d, {"ДОН КОРД ПОВЕРЖЕН! ВЕСЬ СТИЧ-КРИК ТВОЙ.",
                "CAESAR REVERSE // ПОБЕДА В v0.5!"}, State::TITLE);
    }
}

} // namespace Logic
