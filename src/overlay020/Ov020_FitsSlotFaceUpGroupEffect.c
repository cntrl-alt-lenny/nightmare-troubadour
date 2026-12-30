#include "game/ov020_effect.h"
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
extern int func_ov020_021be9b8(int player, int slot);

int Ov020_FitsSlotFaceUpGroupEffect(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x12cb:
    case 0x16e1:
        return 1;
    case 0x17b6:
        return player == data_ov020_0228204c.turnPlayer;
    case 0x17b3:
        return func_ov020_021be9b8(player, slot);
    case 0x1840:
        return func_ov020_021ca8b8(player, slot)->unk0 == 0xfe5;
    }
    return 0;
}
