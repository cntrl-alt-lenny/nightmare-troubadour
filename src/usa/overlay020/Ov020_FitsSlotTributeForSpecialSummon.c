#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int func_ov020_021c4b94(int player, int slot);
extern int func_ov020_021c4ba4(int player, int slot);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Card_HasSameName(int first, int second);

int Ov020_FitsSlotTributeForSpecialSummon(Ov020Effect *effect, int player, int slot) {
    int level;
    int id;

    id = Ov020_GetSlot(player, slot)->card.id;
    if (id == 0) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (effect->player != player) {
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (effect->id) {
    case 0x13fc:
        return func_ov020_021c4b94(player, slot) == 10;
    case 0x140b:
    case 0x15a3:
        level = func_ov020_021c4ba4(player, slot);
        if (level == 0) {
            return 0;
        }
        return Ov020_CountListableCards(effect->player, effect->id, level) != 0;
    case 0x1713:
        return Card_HasSameName(id, 0xfc9);
    case 0x1715:
        return func_ov020_021c4b94(player, slot) == 20;
    }
    return 1;
}
