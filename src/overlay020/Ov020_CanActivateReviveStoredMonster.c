#include "game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_HasFaceUpToonWorld(int arg);

int Ov020_CanActivateReviveStoredMonster(Ov020Effect *effect, Ov020Effect *previous) {
    int copy;
    u32 location;
    int index;
    int player;
    int area;
    Ov020CardWord *entry;

    copy = Ov020_GetSlotEffectValue(effect->player, 11, 0x1415);
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    if (copy >= 0) {
        location = Ov020_FindCard(copy);
        index = (u16)(location >> 16);
        player = location & 0xff;
        area = ((u16)location >> 8) & 0xff;
        entry = Ov020_GetCardWord(player, (u8)area, index);
        if ((u8)area != 14) {
            return 0;
        }
        if (Card_IsMonster(entry->id) != 0 &&
                Ov020_CanSpecialSummonFromGrave(effect->player, player, index) != 0) {
            if (Card_IsToon(entry->id) == 0 || Card_IsSpecialSummonOnly(entry->id) == 0 ||
                    Ov020_HasFaceUpToonWorld(effect->player) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
