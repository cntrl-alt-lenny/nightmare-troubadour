typedef unsigned char u8;
typedef unsigned short u16;
typedef int BOOL;

typedef struct {
    char pad0[0x190];
    int unk190;
} UnkOv022_02268e44;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
    char pad4c[0x18];
    int unk64;
    char pad68[8];
    int unk70;
    char pad74[0x17c];
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    char pad204[0xfc0];
    int unk11c4;
    int unk11c8;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x5cc];
    u8 unk5cc_0 : 3;
} Struct_02096fa8;

typedef struct {
    char pad0[0x30];
    int unk30;
} Struct_02094160;

typedef struct {
    char unk0[0x100];
} UnkRequest;

typedef struct {
    u16 unk0;
    u16 unk2;
    UnkRequest unk4;
} UnkPacket6;

typedef struct {
    u16 unk0;
    UnkRequest unk2;
} UnkPacket11;

struct SoundEntry;

extern UnkOv022_02268e44 data_ov022_02268e44;
extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02096fa8 data_02096fa8;
extern Struct_02094160 gSharedState;

extern BOOL Wireless_IsConnected(void);
extern int func_ov022_02262718(void);
extern BOOL Wireless_IsBusy(void);
extern void Wireless_SetActivity(int value);
extern void func_ov022_0225f590(int arg0);
extern void func_ov022_02262938(void);
extern int func_ov022_02262be4(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern BOOL Wireless_IsParent(void);
extern void func_02012060(int arg0, UnkRequest *request);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern int func_02007aa4(int group, int index, UnkRequest *request);
extern void func_ov022_02262488(void);
extern void func_ov022_0225effc(void);

int func_ov022_02262158(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    data_ov022_02268e44.unk190 = -1;
    if (!Wireless_IsConnected()) {
        scene->unk40 = 0;
        scene->unk48 = 0;
        scene->unk70 = 0;
    } else if (!func_ov022_02262718() && !Wireless_IsBusy()) {
        switch (scene->unk48) {
        case 4:
            Wireless_SetActivity(0);
            if (scene->unk1f0) {
                func_ov022_0225f590(0x18);
                scene->unk48++;
            }
            break;
        case 5:
            func_ov022_02262938();
            if (scene->unk1f4) {
                scene->unk1f4++;
            }
            if (scene->unk1f8) {
                scene->unk1f8++;
            }
            if (scene->unk1f4 > 30 && scene->unk1f8 > 30) {
                if (func_ov022_02262be4()) {
                    switch (scene->unk1fc) {
                    case 0:
                        Wireless_SetActivity(1);
                        scene->unk40 = 2;
                        scene->unk48 = 9;
                        break;
                    case 1:
                        Wireless_SetActivity(2);
                        scene->unk40 = 2;
                        scene->unk48 = 9;
                        break;
                    case 2:
                        Wireless_SetActivity(3);
                        scene->unk40 = 3;
                        scene->unk48 = 12;
                        scene->unk11c4 = scene->unk11c8 = 0;
                        break;
                    case 3:
                        Wireless_SetActivity(4);
                        scene->unk40 = 7;
                        scene->unk48 = 16;
                        break;
                    case 4:
                        Wireless_SetActivity(5);
                        scene->unk48 = 18;
                        scene->unk64 = 0;
                        break;
                    }
                } else {
                    scene->unk1f4 = scene->unk1f8 = 0;
                    func_ov022_0225f590(0x18);
                    Sound_PlayEffect(0x42, -1, 0, 1);
                }
            }
            break;
        case 7:
            scene->unk1fc = scene->unk200 = 1;
            if (scene->unk1f0) {
                if (Wireless_IsParent()) {
                    UnkPacket6 packet;

                    packet.unk0 = 6;
                    packet.unk2 = data_02096fa8.unk5cc_0;
                    func_02012060(0, &packet.unk4);
                    Wireless_Send(3, &packet, sizeof(packet));
                }
                func_ov022_0225f590(2);
                scene->unk48++;
            }
            break;
        case 17:
            if (gSharedState.unk30 >= 0) {
                UnkPacket11 packet;

                packet.unk0 = 0x11;
                func_02007aa4(0, gSharedState.unk30, &packet.unk2);
                Wireless_Send(3, &packet, sizeof(packet));
            } else {
                u16 packet = 0x12;

                Wireless_Send(3, &packet, sizeof(packet));
            }
            scene->unk48 = 4;
            scene->unk1fc = scene->unk200 = 0;
            scene->unk1f0 = 0;
            scene->unk1f4 = scene->unk1f8 = 0;
            break;
        case 20:
            scene->unk48 = 4;
            scene->unk1f0 = 1;
            break;
        }
    }
    func_ov022_02262488();
    func_ov022_0225effc();
    return 0;
}
