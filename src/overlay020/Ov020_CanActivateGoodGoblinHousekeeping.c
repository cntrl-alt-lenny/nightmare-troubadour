#include "game/ov020_effect.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_Duel_DeckCount[];
extern int Ov020_CountInGraveByExactId(int side, u32 id);

int Ov020_CanActivateGoodGoblinHousekeeping(Ov020Effect *effect) {
    u32 inGrave = Ov020_CountInGraveByExactId(effect->player, effect->id);

    return gOv020_Duel_DeckCount[effect->player & 1].unk0 >= inGrave + 1;
}
