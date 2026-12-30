#include "../game/ov020_duel_info.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_UpdateDuelRecordMax(int id, int value);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int Card_IsToken(int id);
extern int Card_HasSameName(int first, int second);
extern void Ov020_SetDuelRecord(int id, int value);

void func_ov020_021b89ac(void) {
    int cards[5];
    int count = 0;
    int unusable = 0;
    int i, j;
    int matching;

    for (i = 0; i <= 4; i++) {
        int found = Ov020_GetSlot(gOv020_DuelInfo.localPlayer, i)->card.id;
        if (found != 0) {
            cards[count++] = found;
            Ov020_UpdateDuelRecordMax(0, Ov020_GetSlotAttack(gOv020_DuelInfo.localPlayer, i));
        }
        if (Ov020_IsZoneUsable(gOv020_DuelInfo.localPlayer ^ 1, i) == 0) {
            unusable++;
        }
    }
    if (count >= 3) {
        for (i = 0; i <= count - 3; i++) {
            if (Card_IsToken(cards[i]) == 0) {
                matching = 0;
                for (j = i + 1; j < count; j++) {
                    if (Card_HasSameName(cards[i], cards[j]) != 0) {
                        matching++;
                    }
                }
                if (matching >= 2) {
                    Ov020_SetDuelRecord(0x1e, 1);
                }
            }
        }
    }
    if (count == 5) {
        Ov020_SetDuelRecord(0x1f, 1);
    }
    if (unusable == 5) {
        Ov020_SetDuelRecord(0x20, 1);
    }
}
