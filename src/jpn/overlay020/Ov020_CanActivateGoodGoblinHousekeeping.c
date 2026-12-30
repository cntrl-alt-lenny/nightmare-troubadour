#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountInGraveByExactId(int side, u32 id);

int Ov020_CanActivateGoodGoblinHousekeeping(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 inGrave = Ov020_CountInGraveByExactId(effect->player, effect->id);

    return gOv020_Duel_DeckCount[effect->player & 1].value >= inGrave + 1;
}
