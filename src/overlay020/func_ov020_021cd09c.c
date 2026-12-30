#include "game/ov020_command.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    u32 pad8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);

void func_ov020_021cd09c(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = (u8)gOv020_CommandQueue.current.a;

    if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
        Unk_021ca8b8 *card = func_ov020_021ca8b8(player, slot);

        card->unk4 = data_ov020_0228204c.unk9AC++;
        func_ov020_021ca198(player, slot, 1, 0);
    }
    gOv020_CommandQueue.active = 0;
}
