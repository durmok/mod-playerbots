/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SCARVALUECONTEXT_H
#define PLAYERBOTS_SCARVALUECONTEXT_H

#include "EncounterHelpers.h"
#include "Group.h"
#include "ScarShared.h"
#include "NamedObjectContext.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Value.h"
#include <vector>

class ScarHerodWhirlwindValue : public ManualSetValue<bool>
{
public:
    ScarHerodWhirlwindValue(PlayerbotAI* botAI) : ManualSetValue<bool>(botAI, false, "scar herod whirlwind") {}
};

class VanillaDungeonScarValueContext : public NamedObjectContext<UntypedValue>
{
public:
    VanillaDungeonScarValueContext()
    {
        creators["scar herod whirlwind"] = &VanillaDungeonScarValueContext::herod_whirlwind;
    }

private:
    static UntypedValue* herod_whirlwind(PlayerbotAI* botAI) { return new ScarHerodWhirlwindValue(botAI); }
};

#endif
