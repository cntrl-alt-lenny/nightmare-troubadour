#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021c2f5c(int player, int a);

int Ov020_CanStillEnterBattlePhase(int player) {
    if (data_ov020_0228204c.turnCount == 0) {
        return 0;
    }
    if ((u32)data_ov020_0228204c.phase > 3) {
        return 0;
    }
    if ((func_ov020_021ca8b8(player, 0xb)->unk14 >> 18) & 1) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x15f0) != 0) {
        return 0;
    }
    if (func_ov020_021c45c8(0, 0x16d4) != 0 && func_ov020_021c2f5c(0, 0x16) == 0) {
        return 0;
    }
    if (func_ov020_021c45c8(1, 0x16d4) != 0 && func_ov020_021c2f5c(1, 0x16) == 0) {
        return 0;
    }
    return 1;
}
