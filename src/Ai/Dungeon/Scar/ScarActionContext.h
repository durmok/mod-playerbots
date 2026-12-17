/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SCARACTIONCONTEXT_H
#define PLAYERBOTS_SCARACTIONCONTEXT_H

#include "ScarActions.h"
#include "NamedObjectContext.h"

class VanillaDungeonScarActionContext : public NamedObjectContext<Action>
{
public:
    VanillaDungeonScarActionContext()
    {
        creators["scar move away from herod whirlwind"] =
            &VanillaDungeonScarActionContext::move_away_from_herod_whirlwind;
    }

private:
    static Action* move_away_from_herod_whirlwind(PlayerbotAI* botAI)
    {
        return new ScarMoveAwayFromHerodWhirlwindAction(botAI);
    }
};

#endif
