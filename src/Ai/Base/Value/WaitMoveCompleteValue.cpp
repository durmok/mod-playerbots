/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Player.h"
#include "PointMovementGenerator.h"
#include "WaitMoveCompleteValue.h"
#include "World.h"

WaitMoveCompleteValue::WaitMoveCompleteValue(PlayerbotAI* botAI, std::string const name)
        : ManualSetValue<WaitMoveComplete*>(botAI, nullptr, name)
{
    value = new WaitMoveComplete();
}

WaitMoveCompleteValue::~WaitMoveCompleteValue() { delete value; }

void WaitMoveComplete::Start(float x, float y, float z)
{
    destPos.setX(x);
    destPos.setY(y);
    destPos.setZ(z);
    startTime = time(nullptr);
}

bool WaitMoveComplete::IsStarted(Player* bot)
{
    if (startTime == 0)
        return false;
    
    if (ShouldStop(bot))
    {
        startTime = 0;
        return false;
    }

    return true;
}

bool WaitMoveComplete::ShouldStop(Player* bot)
{
    time_t now = sWorld.GetGameTime();
    if (now < startTime || now - startTime > 5)
        return true;

    if (bot->isDead())
        return true;

    if (bot->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
        return true;

    PointMovementGenerator<Player>* mg = dynamic_cast<PointMovementGenerator<Player>*>(bot->GetMotionMaster()->top());
    if (!mg)
        return true;

    // check if target point is expected point
    float x, y ,z;
    mg->GetDestination(x, y, z);
    if (!destPos.IsInDist(x, y, z, 0.1))
        return true;
    
    return false;
}