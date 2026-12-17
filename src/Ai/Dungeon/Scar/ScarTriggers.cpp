/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ScarTriggers.h"
#include "EncounterHelpers.h"
#include "ScarShared.h"
#include "Playerbots.h"
#include "Timer.h"

using namespace Scar;

bool ScarHerodWirlwindTrigger::IsActive()
{
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || !target->IsInCombat() || target->IsDead())
        return false;

    // boss Herod
    if (target->GetEntry() != 3975)
        return false;

    // casting whirlwind
    if (!target->HasAura(8989))
        return false;

    if (bot->GetDistance(target) > 8.0f)
        return false;

    return true;
}

