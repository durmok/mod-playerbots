/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FoodActions.h"
#include "Event.h"
#include "Playerbots.h"
#include <algorithm>

namespace
{
constexpr uint32 BG_WS_SPELL_WARSONG_FLAG = 23333;
constexpr uint32 BG_WS_SPELL_SILVERWING_FLAG = 23335;
constexpr uint32 BG_EY_NETHERSTORM_FLAG_SPELL = 34976;

// Graccu's Mince Meat Fruitcake: 5% health and mana per second for 20s. Mana regen is continuous,
// but health regen is applied in 2s lumps of 10%, timed by the server's update loop, not the aura.
constexpr uint32 SPELL_GRACCUS_MINCE_MEAT_FRUITCAKE = 25990;
constexpr uint32 RECOVERY_MAX_MS = 20 * IN_MILLISECONDS;
constexpr uint32 REGEN_TICK_MS = 2 * IN_MILLISECONDS;

bool IsFullMana(Player* bot)
{
    return bot->GetPower(POWER_MANA) >= bot->GetMaxPower(POWER_MANA);
}

// Rounded up since partial ticks provide no regen value.
uint32 RecoveryTicks(uint32 current, uint32 max)
{
    if (!max || current >= max)
        return 0;

    uint32 const missing = max - current;
    uint32 const ticksPerPool = RECOVERY_MAX_MS / REGEN_TICK_MS;
    return (missing * ticksPerPool + max - 1) / max;
}

// Larger gap of the two pools, plus a tick because the next health regen tick can be up to 2s away.
// Capped at the aura's max duration, so the bot never sits longer than a player could.
uint32 FoodCheatRecoveryDurationMs(Player* bot)
{
    uint32 ticks = RecoveryTicks(bot->GetHealth(), bot->GetMaxHealth());

    if (uint32 const maxMana = bot->GetMaxPower(POWER_MANA))
        ticks = std::max(ticks, RecoveryTicks(bot->GetPower(POWER_MANA), maxMana));

    return std::min((ticks + 1) * REGEN_TICK_MS, RECOVERY_MAX_MS);
}

uint32 StartFoodCheatRecovery(Player* bot)
{
    bot->ClearUnitState(UNIT_STATE_CHASE);
    bot->ClearUnitState(UNIT_STATE_FOLLOW);

    if (bot->isMoving())
        bot->StopMoving();

    bot->SetStandState(UNIT_STAND_STATE_SIT);
    bot->CastStop();

    uint32 const durationMs = FoodCheatRecoveryDurationMs(bot);
    bot->AddAura(SPELL_GRACCUS_MINCE_MEAT_FRUITCAKE, bot);
    return durationMs;
}

bool IsDisallowedFoodState(Player* bot)
{
    if (bot->HasUnitState(UNIT_STATE_LOST_CONTROL))
        return true;

    if (bot->getClass() == CLASS_DRUID)
    {
        ShapeshiftForm form = bot->GetShapeshiftForm();
        return form == FORM_TRAVEL || form == FORM_AQUA || form == FORM_FLIGHT || form == FORM_FLIGHT_EPIC ||
               form == FORM_BEAR || form == FORM_DIREBEAR || form == FORM_CAT;
    }

    return bot->getClass() == CLASS_PRIEST && bot->GetShapeshiftForm() == FORM_SPIRITOFREDEMPTION;
}
} // end anonymous namespace

bool DrinkAction::Execute(Event event)
{
    if (IsDisallowedFoodState(bot))
        return false;

    if (botAI->HasCheat(BotCheatMask::food))
    {
        SetDuration(StartFoodCheatRecovery(bot));
        return true;
    }

    return UseItemAction::Execute(event);
}

bool DrinkAction::isUseful()
{
    if (!bot->GetMaxPower(POWER_MANA)) // no mana pool to refill
        return false;

    return !IsFullMana(bot) || (botAI->HasCheat(BotCheatMask::food) && !bot->IsFullHealth());
}

bool DrinkAction::isPossible()
{
    if (bot->IsInCombat() || bot->IsMounted() || IsDisallowedFoodState(bot))
        return false;

    if (bot->HasAura(BG_WS_SPELL_WARSONG_FLAG) || bot->HasAura(BG_WS_SPELL_SILVERWING_FLAG) ||
        bot->HasAura(BG_EY_NETHERSTORM_FLAG_SPELL))
    {
        return false;
    }

    return botAI->HasCheat(BotCheatMask::food) || UseItemAction::isPossible();
}

bool EatAction::Execute(Event event)
{
    if (IsDisallowedFoodState(bot))
        return false;

    if (botAI->HasCheat(BotCheatMask::food))
    {
        SetDuration(StartFoodCheatRecovery(bot));
        return true;
    }

    return UseItemAction::Execute(event);
}

bool EatAction::isUseful()
{
    return !bot->IsFullHealth() || (botAI->HasCheat(BotCheatMask::food) && !IsFullMana(bot));
}

bool EatAction::isPossible()
{
    if (bot->IsInCombat() || bot->IsMounted() || IsDisallowedFoodState(bot))
        return false;

    if (bot->HasAura(BG_WS_SPELL_WARSONG_FLAG) || bot->HasAura(BG_WS_SPELL_SILVERWING_FLAG) ||
        bot->HasAura(BG_EY_NETHERSTORM_FLAG_SPELL))
    {
        return false;
    }

    return botAI->HasCheat(BotCheatMask::food) || UseItemAction::isPossible();
}

uint32 selectFoodForLevel(uint32 level) {
    if (level < 12)
        return 433;
    else if (level < 22)
        return 434;
    else if (level < 32)
        return 435;
    else if (level < 42)
        return 1127;
    else if (level < 52)
        return 1129;
    else if (level < 60)
        return 1131;
    else if (level < 65)
        return 29073;
    else if (level < 70)
        return 22018;
    else if (level < 75)
        return 43015;
    else if (level < 80)
        return 61251;
    else
        return 61253;
}

uint32 selectDrinkForLevel(uint32 level) {
    if (level < 10)
        return 430;
    else if (level < 20)
        return 431;
    else if (level < 30)
        return 432;
    else if (level < 40)
        return 1133;
    else if (level < 50)
        return 1135;
    else if (level < 60)
        return 1137;
    else if (level < 65)
        return 22734;
    else if (level < 70)
        return 27089;
    else if (level < 75)
        return 42917;
    else if (level < 80)
        return 61255;
    else
        return 61257;
}

bool EatDrinkAction::Execute(Event /*event*/)
{
    bot->ClearUnitState(UNIT_STATE_CHASE);
    bot->ClearUnitState(UNIT_STATE_FOLLOW);

    if (bot->isMoving())
        bot->StopMoving();
    if (bot->GetMotionMaster()->GetCurrentMovementGeneratorType() != IDLE_MOTION_TYPE)
        bot->GetMotionMaster()->Clear(false);

    bot->SetStandState(UNIT_STAND_STATE_SIT);

    if (AI_VALUE2(uint8, "health", GetTargetName()) < 100)
        bot->AddAura(selectFoodForLevel(bot->GetLevel()), bot);
    if (AI_VALUE2(bool, "has mana", GetTargetName()) &&
        AI_VALUE2(uint8, "mana", GetTargetName()) < 100)
        bot->AddAura(selectDrinkForLevel(bot->GetLevel()), bot);
    return true;
}

bool EatDrinkAction::isUseful() { 
    return true;
}

bool EatDrinkAction::isPossible()
{
    if (bot->IsInCombat() || bot->IsMounted() || IsDisallowedFoodState(bot) || bot->isMoving())
        return false;

    if (bot->HasAura(BG_WS_SPELL_WARSONG_FLAG) || bot->HasAura(BG_WS_SPELL_SILVERWING_FLAG) ||
        bot->HasAura(BG_EY_NETHERSTORM_FLAG_SPELL))
    {
        return false;
    }

    if (bot->IsNonMeleeSpellCast(false))
        return false;

    return true;
}
