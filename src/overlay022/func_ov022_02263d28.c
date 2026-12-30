#include "game/ov022_shared.h"
#include "game/save.h"
#include "game/shared_scene.h"

typedef struct {
    char unk0[0x100];
} UnkRequest;

extern BOOL func_0201a42c(int channel, void *buffer);
extern void func_ov022_0225f590(int arg0);
extern void func_020120bc(int arg0, UnkRequest *request);
extern void func_02012060(int arg0, UnkRequest *request);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

int func_ov022_02263d28(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    u16 packet[256];

    if (!func_0201a42c(3, packet)) {
        return 0;
    }
    switch (packet[0]) {
    case 5:
        data_ov022_02267e44.unk60 = 1;
        func_ov022_0225f590(0x1b);
        break;
    case 6:
        gSharedState.unkb90[1] = packet[1];
        func_020120bc(0, (UnkRequest *)&packet[2]);
        packet[0] = 7;
        packet[1] = gSave.nameLanguage;
        func_02012060(1, (UnkRequest *)&packet[2]);
        Wireless_Send(3, packet, 0x104);
        break;
    case 7:
        gSharedState.unkb90[1] = packet[1];
        func_020120bc(1, (UnkRequest *)&packet[2]);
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
