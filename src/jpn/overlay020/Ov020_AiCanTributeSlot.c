#include "../game/ov020_ai.h"
#include "../game/ov020_summon_rules.h"

int Ov020_AiCanTributeSlot(int player, int slotPlayer, int slot, int forSummon) {
    if (forSummon != 0) {
        return func_ov020_021c1568(player, slotPlayer, slot);
    }
    return Ov020_CanTribute(player, slotPlayer, slot);
}
