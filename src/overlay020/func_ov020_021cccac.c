#include "game/ov020_command.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_02281060[];
extern Ov020PlayerCount data_ov020_02281068[];
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_021c5918(int player, u16 idx);
extern int func_ov020_021bdbe4(int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int func_ov020_021bdcc0(int player, int idx);
extern void func_ov020_021c57fc(int player, u16 idx);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021bdc34(int player, int copy);

void func_ov020_021cccac(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.current.a;
    int copy = gOv020_CommandQueue.current.b;
    int flag = gOv020_CommandQueue.current.c & 1;
    int handIndex;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (area == 0xe) {
            if (func_ov020_021bdd4c(player, copy) != data_ov020_02281060[player & 1].count - 1) {
                func_ov020_021c5918(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, func_ov020_021bdbe4(copy));
            }
        }
        if (area == 0xf) {
            if (func_ov020_021bdcc0(player, copy) != data_ov020_02281068[player & 1].count - 1) {
                func_ov020_021c57fc(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, func_ov020_021bdbe4(copy));
            }
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        if (area != 0xb) {
            handIndex = 0;
        } else {
            handIndex = func_ov020_021bdc34(player, copy);
        }
        Ov020_StartScreenCommand(0x17, (u16)((u8)player | ((u8)flag << 8)), area, handIndex);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x17) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
