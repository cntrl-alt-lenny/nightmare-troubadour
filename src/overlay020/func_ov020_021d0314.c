#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"

typedef struct {
    u8 pad0[0x24];
    int unk24;
    int unk28;
    int pad2c;
    int unk30;
    int unk34;
    u8 pad38[0x794];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021d0314(void) {
    int sender = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int winner = gOv020_CommandQueue.current.a;

    if (gOv020_CommandQueue.step == 0) {
        if (sender == (gOv020_DuelInfo.localPlayer ^ 1)) {
            int flags[2];
            int i;

            switch (winner) {
            case 1:
                winner = 2;
                break;
            case 2:
                winner = 1;
                break;
            }
            flags[0] = gOv020_CommandQueue.current.b;
            flags[1] = gOv020_CommandQueue.current.c;
            for (i = 0; i < 2; i++) {
                int value = flags[i];

                data_ov020_0228104c[i & 1].unk24 = value & 1;
                data_ov020_0228104c[i & 1].unk28 = (value >> 1) & 1;
                data_ov020_0228104c[i & 1].unk30 = (value >> 2) & 1;
                data_ov020_0228104c[i & 1].unk34 = (value >> 3) & 1;
            }
        }
        Ov020_StartScreenCommand(2, winner, 0, 0);
        gOv020_CommandQueue.step++;
        return;
    }
    if (Ov020_IsScreenCommandBusy(2) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
