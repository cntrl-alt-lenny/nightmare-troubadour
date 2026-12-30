#include "game/ov020_command.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

void func_ov020_021cd034(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.current.a;
    int value = gOv020_CommandQueue.current.b;
    int add = gOv020_CommandQueue.current.c;
    int slot = (u8)target;

    if (add != 0) {
        func_ov020_021ca8b8(player, slot)->unk10 += value;
    } else {
        func_ov020_021ca8b8(player, slot)->unk10 = value;
    }
    gOv020_CommandQueue.active = 0;
}
