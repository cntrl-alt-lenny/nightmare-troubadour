#include "game/ov022_shared.h"

extern int func_0201a42c(int sender, u16 *dst);
extern void Ov022_LoadTradeCard(int slot, int card);
extern void func_ov022_022668fc(int isDone);
extern BOOL Wireless_IsParent(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

int func_ov022_022658e4(void) {
    u16 packet[256];
    Ov022_02267e44 *scene = &data_ov022_02267e44;

    if (func_0201a42c(6, packet) == 0) {
        return 0;
    }
    switch (packet[0]) {
    case 10:
        scene->unk40 = 1;
        scene->unk48 = 4;
        break;
    case 11:
        scene->unk121c = 1;
        scene->unk11c4[1] = 0;
        scene->unk120c[0] = 0;
        break;
    case 12: {
        int i;

        scene->unk121c = 0;
        scene->unk11c4[1] = packet[1];
        scene->unk1204[1] = 0;
        for (i = 0; i < scene->unk11c4[1]; i++) {
            /* The card list at 0x11e8, reached in words from the scene. */
            ((int *)scene + i)[0x47a] = packet[i + 2];
            Ov022_LoadTradeCard(i + 7, ((int *)scene + i)[0x47a]);
        }
        break;
    }
    case 13:
        scene->unk1204[0] = packet[1];
        Sound_PlayEffect(0x38, -1, 0, 1);
        break;
    case 14:
        scene->unk1204[0] = packet[1];
        scene->unk120c[1] = 1;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        break;
    case 15:
        if (packet[1] != 0) {
            scene->unk1214[1] = 1;
            Sound_PlayEffect(0x3a, -1, 0, 1);
        } else {
            if (scene->unk48 == 0xd) {
                func_ov022_022668fc(0);
            }
            Sound_PlayEffect(0x42, -1, 0, 1);
        }
        break;
    case 16:
        if (Wireless_IsParent() == 0) {
            Wireless_Send(6, packet, 2);
        }
        func_ov022_022668fc(1);
        break;
    }
    return 1;
}
