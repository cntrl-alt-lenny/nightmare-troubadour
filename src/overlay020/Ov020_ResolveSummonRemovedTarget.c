#include "game/ov020_duel.h"
#include "game/ov020_effect.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021c5014(int player, int cardPlayer, int index);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveSummonRemovedTarget(Ov020Effect *effect) {
    u32 location;
    int index;
    int area;
    int player;
    u16 cardIndex;

    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        location = Ov020_FindCard(effect->targets[0]);
        index = (location >> 16) & 0xffff;
        area = ((u16)location >> 8) & 0xff;
        player = location & 0xff;
        cardIndex = index;
        if (area == 15) {
            if (func_ov020_021c5014(effect->player, player, cardIndex) != 0) {
                Ov020_StartSpecialSummonAskPosition(effect->player,
                        &gOv020_Duel.players[(u8)location & 1].removed[(u16)index], 1, 0);
            }
        }
    }
    return 0;
}
