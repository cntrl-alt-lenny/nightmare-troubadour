#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_saved_slots.h"

static inline u32 location(u8 player, u8 zone, u16 index) {
    u16 pos = player | (zone << 8);
    return pos | ((u32)index << 16);
}

u32 Ov020_FindCard(u32 copy) {
    int p;
    int j;

    for (p = 0; p < 2; p++) {
        for (j = 0; j <= 10; j++) {
            if (Ov020_GetSlot(p, j)->card.id != 0
                && copy == Ov020_GetSlot(p, j)->card.player
                              + Ov020_GetSlot(p, j)->card.index * 2) {
                return location(p, j, 0);
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < gOv020_Duel.players[p & 1].graveCount; j++) {
            if (copy == gOv020_Duel.players[p & 1].grave[j].player
                            + gOv020_Duel.players[p & 1].grave[j].index * 2) {
                return location(p, 14, j);
            }
        }
        for (j = 0; j < gOv020_Duel.players[p & 1].removedCount; j++) {
            if (copy == gOv020_Duel.players[p & 1].removed[j].player
                            + gOv020_Duel.players[p & 1].removed[j].index * 2) {
                return location(p, 15, j);
            }
        }
        for (j = 0; j < gOv020_Duel.players[p & 1].deckCount; j++) {
            if (copy == gOv020_Duel.players[p & 1].deck[j].player
                            + gOv020_Duel.players[p & 1].deck[j].index * 2) {
                return location(p, 13, j);
            }
        }
        for (j = 0; j < gOv020_Duel.players[p & 1].extraCount; j++) {
            if (copy == gOv020_Duel.players[p & 1].extra[j].player
                            + gOv020_Duel.players[p & 1].extra[j].index * 2) {
                return location(p, 12, j);
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < gOv020_Duel.players[p & 1].handCount; j++) {
            if (copy == gOv020_Duel.players[p & 1].hand[j].player
                            + gOv020_Duel.players[p & 1].hand[j].index * 2) {
                return location(p, 11, j);
            }
        }
    }
    for (p = 0; p < 2; p++) {
        if (copy == gOv020_SavedBattleSlots[p].card.player
                        + gOv020_SavedBattleSlots[p].card.index * 2) {
            int player = p == 0 ? gOv020_Battle.player : gOv020_Battle.other;
            int zone = p == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
            return location(player, zone, 0xffff);
        }
    }
    return 0x1000;
}
