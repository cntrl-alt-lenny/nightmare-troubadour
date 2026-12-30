#include "game/ov020_battle.h"
#include "game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFaceUpCardsOfExcept(int player, int card, int slot);

int Ov020_CanActivateRedirectAttackOnOwnMonster(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous && previous->id == effect->id) {
        return 0;
    }
    if (effect->event == 0x12 || effect->event == 0x13) {
        int player = gOv020_Battle.other;
        int slot = gOv020_Battle.otherSlot;

        if (gOv020_Battle.player == 1 - effect->player && player == effect->player && slot <= 4 &&
                func_ov020_021ca8b8(player, slot)->id != 0 &&
                Ov020_CountFaceUpCardsOfExcept(player, 0x13c7, slot) > 0) {
            return 1;
        }
    }
    return 0;
}
