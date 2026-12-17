/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ScarActions.h"
#include "ScarShared.h"
#include "Playerbots.h"
#include "Timer.h"
#include <algorithm>
#include <cmath>

using namespace Scar;

bool ScarMoveAwayFromHerodWhirlwindAction::Execute(Event /*event*/)
{
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target)
        return false;

    if (bot->GetDistance(target) > 8.0f)
        return false;

    float distance = 8.1f;
    // if (!PlayerbotAI::IsMelee(bot))

    return MoveAway(target, distance);
}

bool ScarMoveAwayFromHerodWhirlwindAction::isUseful()
{
    return true;
}

