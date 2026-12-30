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

void func_ov020_021cff08(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    u16 enabled = gOv020_CommandQueue.current.b;
    u16 bit = gOv020_CommandQueue.current.a;

    if (enabled != 0) {
        func_ov020_021ca8b8(player, 11)->unk14 |= 1u << bit;
    } else {
        func_ov020_021ca8b8(player, 11)->unk14 &= ~(1u << bit);
    }
    gOv020_CommandQueue.active = 0;
}
