#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

int Ov020_ResolveSilentFiend(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        u32 location = Ov020_FindCard(effect->targets[0]);
        u16 low = location;
        u8 area = low >> 8;
        u8 gravePlayer = location;
        u16 graveIndex = location >> 16;

        if (area == 0xe && Ov020_CanSpecialSummonFromGrave(effect->player, gravePlayer, graveIndex) != 0) {
            func_ov020_0223efb8(effect->player, &gOv020_Duel.players[gravePlayer & 1].grave[graveIndex],
                    1, 1, (effect->id << 16) | 0x20);
            return 0x7f;
        }
    }
    return 0;
}
