#include "game/ov020_command.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

void func_ov020_021caee8(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int i;

    for (i = 0; i < 5; i++) {
        func_ov020_021ca8b8(player, i)->unk14 &= ~0x200000;
        func_ov020_021ca8b8(player, i)->unk14 &= ~0x400000;
    }
    gOv020_CommandQueue.active = 0;
}
