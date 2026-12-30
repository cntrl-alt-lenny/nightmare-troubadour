#include "game/ov022_shared.h"
#include "game/shared_scene.h"
#include "game/named_deck.h"

struct SoundEntry;

extern int func_0201a42c(int sender, u16 *dst);
extern void func_ov022_0225f590(int arg0);
extern void func_020120bc(int player, const NamedDeck *source);
extern void func_02012060(int arg0, NamedDeck *request);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

int func_ov022_02262718(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    u16 packet[256];
    u16 ready;

    if (!func_0201a42c(3, packet)) {
        return 0;
    }
    switch (packet[0]) {
    case 2:
        scene->unk1f0 = 1;
        break;
    case 3:
        scene->unk200 = packet[1];
        scene->unk1f8 = 0;
        func_ov022_0225f590(0x18);
        Sound_PlayEffect(0x4c, -1, 0, 1);
        break;
    case 4:
        scene->unk200 = packet[1];
        scene->unk1f8 = 1;
        func_ov022_0225f590(0x19);
        Sound_PlayEffect(0x3a, -1, 0, 1);
        break;
    case 6:
        func_020120bc(0, (NamedDeck *)&packet[2]);
        packet[0] = 7;
        func_02012060(1, (NamedDeck *)&packet[2]);
        Wireless_Send(3, packet, 0x104);
        break;
    case 7:
        func_020120bc(1, (NamedDeck *)&packet[2]);
        packet[0] = 8;
        gSharedState.random = gSharedState.frame & 0xffff;
        packet[1] = gSharedState.random;
        Wireless_Send(3, packet, 4);
        break;
    case 8:
        gSharedState.random = packet[1];
        packet[0] = 9;
        Wireless_Send(3, packet, 2);
        scene->unk40 = 5;
        break;
    case 9:
        scene->unk40 = 5;
        break;
    case 17:
        func_020120bc(0, (NamedDeck *)&packet[1]);
        scene->unk40 = 7;
        scene->unk48 = 4;
        break;
    case 18:
        scene->unk48 = 4;
        scene->unk1fc = scene->unk200 = 0;
        scene->unk1f4 = scene->unk1f8 = 0;
        scene->unk1f0 = 1;
        ready = 2;
        Wireless_Send(3, &ready, 2);
        break;
    }
    return 1;
}
