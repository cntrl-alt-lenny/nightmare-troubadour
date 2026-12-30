#include "../game/ov020_player_fields.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c23c8(int player, int cardId);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int func_ov020_02231de0(int player) {
    if (Ov020_CountActiveCards(0x1401) == 0) {
        u32 limit = 6;
        u32 count;

        if (Ov020_SlotHasEffect(player, 11, 0x159f) != 0) {
            limit = 7;
        }
        if (func_ov020_021c23c8(1 - player, 0x1800) != 0) {
            limit = 5;
        }
        count = gOv020_HandCounts[player & 1].value;
        if (count > limit) {
            Ov020_RequestDiscard(player, count - limit, 0, 0);
            return 0;
        }
    }
    return 1;
}
