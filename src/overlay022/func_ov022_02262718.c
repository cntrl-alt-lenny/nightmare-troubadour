#include "game/main_shared.h"

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
    char pad4c[0x1a4];
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x2c];
    int unk2c;
    char pad30[0xbdc];
    int unkc0c;
} Struct_02094160;

typedef struct {
    char unk0[0x100];
} UnkRequest;

struct SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02094160 gSharedState;

extern BOOL func_0201a42c(int channel, void *buffer);
extern void func_ov022_0225f590(int arg0);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_020120bc(int arg0, DeckRecord *request);
extern void func_02012060(int arg0, void *request);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

int func_ov022_02262718(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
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
        func_020120bc(0, (DeckRecord *)((UnkRequest *)&packet[2]));
        packet[0] = 7;
        func_02012060(1, (void *)((UnkRequest *)&packet[2]));
        Wireless_Send(3, packet, 0x104);
        break;
    case 7:
        func_020120bc(1, (DeckRecord *)((UnkRequest *)&packet[2]));
        packet[0] = 8;
        gSharedState.unkc0c = gSharedState.unk2c & 0xffff;
        packet[1] = gSharedState.unkc0c;
        Wireless_Send(3, packet, 4);
        break;
    case 8:
        gSharedState.unkc0c = packet[1];
        packet[0] = 9;
        Wireless_Send(3, packet, 2);
        scene->unk40 = 5;
        break;
    case 9:
        scene->unk40 = 5;
        break;
    case 17:
        func_020120bc(0, (DeckRecord *)((UnkRequest *)&packet[1]));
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
