#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int func_ov020_0221ffd8(int id, int idx);
extern int func_ov020_0221ff34(int player, int idx);
extern int Ov020_FindFreeMonsterZone(int player);
extern int func_ov020_0221f95c(Ov020Effect *effect, int player, int arg2, int slot);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int func_ov020_0221fe74(int player, int id);
extern int func_ov020_0221fdcc(int player);

int func_ov020_0221f644(Ov020Effect *effect, int idx) {
    int slot;
    int total;

    if (func_ov020_0221ffd8(effect->id, idx) == 0) {
        return 0;
    }
    if (func_ov020_0221ff34(effect->player, idx) == 0) {
        return 0;
    }
    effect->targets[0] = idx;
    if (Ov020_FindFreeMonsterZone(effect->player) < 0) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(effect->player, slot)->card.id != 0) {
                gOv020_Chain.resolveValue = data_ov020_0227bcc4[idx].unk0_26;
                gOv020_Chain.resolveValue2 = 0xff;
                if (func_ov020_0221f95c(effect, effect->player, 0, slot) != 0 &&
                    Ov020_IsZoneUsable(effect->player, slot) != 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    total = func_ov020_0221fe74(effect->player, data_ov020_0227bcc4[idx].unk0_0);
    total += func_ov020_0221fdcc(effect->player);
    return total >= (int)data_ov020_0227bcc4[idx].unk0_26;
}
