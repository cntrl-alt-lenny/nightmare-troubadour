#include "../game/ov020_player.h"

typedef struct {
    int ids[3];
} Unk_0227e6f4;

extern Unk_0227e6f4 data_ov020_0227c0b0;
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int Ov020_CountInHand(int player, int cardId);

int func_ov020_0223b308(int player) {
    int slot;
    int freeZones = Ov020_CountFreeMonsterZones(player);
    Unk_0227e6f4 required = data_ov020_0227c0b0;
    int i;

    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        int id = required.ids[i];
        int found = 0;

        for (slot = 0; slot <= 4; slot++) {
            if (id == Ov020_GetSlot(player, slot)->card.id && Ov020_CanTribute(player, player, slot)) {
                found = 1;
                if (Ov020_IsZoneUsable(player, slot)) {
                    freeZones++;
                }
            }
        }
        for (slot = 0; slot <= 4; slot++) {
            if (id == Ov020_GetSlot(1 - player, slot)->card.id &&
                    Ov020_CanTribute(player, 1 - player, slot) &&
                    Ov020_GetSlot(1 - player, slot)->faceUp) {
                found = 1;
                break;
            }
        }
        if (!(found | Ov020_CountInHand(player, (u16)id))) {
            return 0;
        }
    }
    return freeZones != 0;
}
