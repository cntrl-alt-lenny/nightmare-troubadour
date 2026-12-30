#include "game/ov020_command.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_IsScreenCommandBusy(int kind);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021d16dc(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int card = gOv020_CommandQueue.current.a;
    int slot = gOv020_CommandQueue.current.b;
    int mode = gOv020_CommandQueue.current.c;

    switch (gOv020_CommandQueue.step) {
    case 0:
        gOv020_CommandQueue.step++;
    case 1:
        if (Ov020_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        if (mode == 2) {
            int unkC = func_ov020_021ca8b8(player, slot)->unkC;
            int unk8 = func_ov020_021ca8b8(player, slot)->unk8;

            Ov020_StartScreenCommand(0x34, (u16)((u8)player | ((u8)slot << 8)),
                    (u16)((u8)unkC | ((u8)unk8 << 8)), card);
        } else {
            Ov020_StartScreenCommand(0x33, player, slot, card);
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x33) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
