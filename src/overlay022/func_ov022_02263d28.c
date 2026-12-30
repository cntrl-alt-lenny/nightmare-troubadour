typedef unsigned char u8;
typedef unsigned short u16;
typedef int BOOL;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[0x1c];
    int unk60;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x2c];
    int unk2c;
    char pad30[0xb64];
    int unkb94;
    char padb98[0x74];
    int unkc0c;
} Struct_02094160;

typedef struct {
    char pad0[0x5cc];
    u8 unk5cc_0 : 3;
} Struct_02096fa8;

typedef struct {
    char unk0[0x100];
} UnkRequest;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02094160 gSharedState;
extern Struct_02096fa8 data_02096fa8;

extern BOOL func_0201a42c(int channel, void *buffer);
extern void func_ov022_0225f590(int arg0);
extern void func_020120bc(int arg0, UnkRequest *request);
extern void func_02012060(int arg0, UnkRequest *request);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

int func_ov022_02263d28(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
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
        gSharedState.unkb94 = packet[1];
        func_020120bc(0, (UnkRequest *)&packet[2]);
        packet[0] = 7;
        packet[1] = data_02096fa8.unk5cc_0;
        func_02012060(1, (UnkRequest *)&packet[2]);
        Wireless_Send(3, packet, 0x104);
        break;
    case 7:
        gSharedState.unkb94 = packet[1];
        func_020120bc(1, (UnkRequest *)&packet[2]);
        packet[0] = 8;
        gSharedState.unkc0c = gSharedState.unk2c & 0xffff;
        packet[1] = gSharedState.unkc0c;
        Wireless_Send(3, packet, 4);
        break;
    case 8:
        gSharedState.unkc0c = packet[1];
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
