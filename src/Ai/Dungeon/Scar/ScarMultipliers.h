/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SCARMULTIPLIERS_H
#define PLAYERBOTS_SCARMULTIPLIERS_H

#include "Multiplier.h"

class ScarHerodWhirlwindMultiplier : public Multiplier
{
public:
    ScarHerodWhirlwindMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "scar herod whirlwind") {}
    float GetValue(Action* action) override;
};

#endif
