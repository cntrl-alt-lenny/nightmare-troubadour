#include "../game/ov022_shared.h"
#include "../game/save.h"
#include "../game/shared_scene.h"
#include "../game/named_deck.h"

extern int func_0201a278(int sender, u16 *dst);
extern void func_ov022_022765b0(int arg0);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

int func_ov022_0227acc0(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    u16 packet[256];

    if (!func_0201a278(3, packet)) {
        return 0;
    }
    switch (packet[0]) {
    case 5:
        data_ov022_0227ed84.unk60 = 1;
        func_ov022_022765b0(0x1b);
        break;
    case 6:
        gSharedState.unkb90[1] = packet[1];
        func_02011efc(0, &packet[2]);
        packet[0] = 7;
        packet[1] = gSave.nameLanguage;
        func_02011ea0(1, &packet[2]);
        Wireless_Send(3, packet, 0x104);
        break;
    case 7:
        gSharedState.unkb90[1] = packet[1];
        func_02011efc(1, &packet[2]);
        packet[0] = 8;
        gSharedState.random = gSharedState.frame & 0xffff;
        packet[1] = gSharedState.random;
        Wireless_Send(3, packet, 4);
        break;
    case 8:
        gSharedState.random = packet[1];
        packet[0] = 9;
        Wireless_Send(3, packet, 2);
        scene->unk40 = 4;
        break;
    case 9:
        scene->unk40 = 4;
        break;
    }
    return 1;
}
