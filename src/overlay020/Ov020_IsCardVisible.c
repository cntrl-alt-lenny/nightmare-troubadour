#include "game/ov020_battle.h"
#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_saved_slots.h"

typedef struct {
    u16 unk0[0x7cc / 2];
} Unk_02281758;

extern Unk_02281758 data_ov020_02281758[];
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_IsHandOpen(int player);

int Ov020_IsCardVisible(int player, int area, int index) {
    int slot;
    Ov020Slot *saved;

    switch (area) {
    case 12:
        return 0;
    case 13: {
        Ov020CardWord *card = &gOv020_Duel.players[player & 1].deck[index];
        return Ov020_SlotHasEffectValue(player, 0xb, 0x12a1, card->index * 2 + card->player)
                ^ ((gOv020_Duel.flags >> 2) & 1);
    }
    case 14:
        return 1;
    case 15: {
        int value = data_ov020_02281758[player & 1].unk0[index];
        switch (value & 0xff) {
        case 0x80:
            return 0;
        case 0x40:
            return (((value >> 8) & 0xff) >> 1) & 1;
        default:
            return 1;
        }
    }
    case 11:
        if (player == gOv020_DuelInfo.localPlayer || Ov020_IsHandOpen(player) != 0) {
            return 1;
        }
        return 0;
    }
    slot = area + index;
    if (slot > 10) {
        if (player == gOv020_Battle.player && area == gOv020_Battle.slot) {
            saved = &gOv020_SavedBattleSlots[0];
        } else {
            saved = &gOv020_SavedTargetSlot;
        }
        return saved->faceUp;
    }
    return Ov020_GetSlot(player, slot)->faceUp;
}
