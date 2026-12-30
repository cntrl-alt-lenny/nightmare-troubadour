#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3160(int player, u32 id);

int Ov020_CanActivateCocoonOfEvolution(Ov020Effect *effect) {
    if ((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 17) & 1) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    return func_ov020_021c3160(effect->player, effect->id) != 0;
}
