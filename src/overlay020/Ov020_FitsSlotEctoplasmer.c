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
extern int Ov020_CanTribute(int player, int a, int b);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_FitsSlotEctoplasmer(Ov020Effect *effect, int player, int slot) {
    if (Ov020_CanTribute(data_ov020_0228204c.turnPlayer, player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
