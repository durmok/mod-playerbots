/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ScarMultipliers.h"
#include "ScarTriggers.h"
#include "ScarActions.h"
#include "ScarShared.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"

float ScarHerodWhirlwindMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action))
        return 1.0f;

    if (dynamic_cast<ScarMoveAwayFromHerodWhirlwindAction*>(action))
        return 1.0f;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || !target->IsInCombat() || target->IsDead())
        return 1.0f;

    // boss Herod
    if (target->GetEntry() != 3975)
        return 1.0f;

    // casting whirlwind
    if (!target->HasAura(8989))
        return 1.0f;

    return 0.0f;
}