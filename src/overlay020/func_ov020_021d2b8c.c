#include "game/ov020_command.h"
#include "game/ov020_shared.h"

typedef struct {
    int randomSeed;
    int localPlayer;
    u8 pad8[0x1e8 - 0x8];
    int unk1E8;
} Ov020DuelInfo;

extern Ov020PlayerCount data_ov020_0228104c[];
extern Ov020PlayerCount data_ov020_02281078[];
extern Ov020DuelInfo gOv020_DuelInfo;
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021d2b8c(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int draw = gOv020_CommandQueue.current.a == 0 ? 1 : 0;

    switch (gOv020_CommandQueue.step) {
    case 0:
        Ov020_StartScreenCommand(0x30, player, draw, 0);
        Ov020_StartScreenCommand(0xd, player, 0, 0);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x30) != 0) {
            return;
        }
        data_ov020_0228104c[player & 1].count = 0;
        if (draw == 0) {
            gOv020_DuelInfo.unk1E8 = 1;
        } else {
            data_ov020_02281078[(1 - player) & 1].count = 1;
        }
        gOv020_CommandQueue.active = 0;
        return;
    }
}
