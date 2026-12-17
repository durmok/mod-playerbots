/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SCARTRIGGERCONTEXT_H
#define PLAYERBOTS_SCARTRIGGERCONTEXT_H

#include "NamedObjectContext.h"
#include "ScarTriggers.h"

class VanillaDungeonScarTriggerContext : public NamedObjectContext<Trigger>
{
public:
    VanillaDungeonScarTriggerContext()
    {
        creators["scar herod whirlwind"] = &VanillaDungeonScarTriggerContext::herod_whirlwind;
    }

private:
    static Trigger* herod_whirlwind(PlayerbotAI* botAI) { return new ScarHerodWirlwindTrigger(botAI); }
};

#endif
