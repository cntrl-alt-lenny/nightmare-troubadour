typedef unsigned short u16;
typedef int BOOL;

typedef struct {
    char pad0[0xf4];
    u16 unkf4;
} Unk_020974a8;

typedef struct {
    char pad0[0xba8];
    char unkba8[2];
} SharedState;

typedef struct {
    int unk0;
    char pad4[0x24];
} UnkOv022Sprite;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
    char pad4c[8];
    int unk54;
    char pad58[4];
    int unk5c;
    char pad60[0xc];
    int unk6c;
    char pad70[0x2c];
    UnkOv022Sprite unk9c[4];
} UnkOv022_02267e44;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    char unk6[0x14];
} PlayerPacket;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern SharedState gSharedState;
extern Unk_020974a8 data_020974a8;
extern char data_02094d22[];

extern void Wireless_ClearReceived(void);
extern int func_ov022_0225fda8(void);
extern BOOL Wireless_IsBusy(void);
extern void func_02019c18(void);
extern void func_ov022_02260e08(void);
extern void func_ov022_02261834(int arg0);
extern int Wireless_GetState(void);
extern void func_02019ba8(void);
extern void func_ov022_022609c8(void);
extern int Wireless_CountParents(void);
extern void func_ov022_022610d0(void);
extern void MIi_CpuCopy16(const void *src, void *dst, unsigned int size);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern void func_ov022_0226170c(int arg0, int arg1);
extern void func_ov022_0225fe4c(void);
extern void func_ov022_0225effc(void);

int func_ov022_0225fb60(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    if (scene->unk48 == 0) {
        Wireless_ClearReceived();
    }
    if (func_ov022_0225fda8() == 0 && Wireless_IsBusy() == 0) {
        switch (scene->unk48) {
        case 0:
            scene->unk9c[scene->unk6c % 4].unk0 = 4;
            func_02019c18();
            func_ov022_02260e08();
            func_ov022_02261834(0);
            break;
        case 1:
            switch (Wireless_GetState()) {
            case 0:
                scene->unk54++;
                if (scene->unk54 >= 8) {
                    scene->unk54 = 0;
                    func_02019ba8();
                }
                break;
            case 1:
                scene->unk48 = 0;
                break;
            case 2:
                func_ov022_022609c8();
                break;
            }
            if (Wireless_CountParents() != 0) {
                func_ov022_02261834(2);
            } else {
                func_ov022_02261834(1);
            }
            break;
        case 2:
            switch (Wireless_GetState()) {
            case 3:
                func_ov022_022610d0();
                func_ov022_02261834(3);
                break;
            case 4: {
                PlayerPacket packet;

                packet.unk0 = 0;
                packet.unk2 = data_020974a8.unkf4;
                packet.unk4 = gSharedState.unkba8[1];
                MIi_CpuCopy16(data_02094d22, packet.unk6, sizeof(packet.unk6));
                Wireless_Send(2, &packet, sizeof(packet));
                func_ov022_0226170c(5, 0);
                scene->unk48++;
                break;
            }
            case 0:
            case 1:
            case 2:
                scene->unk48 = 0;
                break;
            }
            break;
        case 3:
            switch (Wireless_GetState()) {
            case 3:
                func_ov022_022610d0();
                break;
            case 4:
                switch (scene->unk5c) {
                case 1:
                    scene->unk40 = 1;
                    scene->unk48++;
                    break;
                case 2:
                    func_02019c18();
                    scene->unk48 = 0;
                    break;
                }
                func_ov022_02261834(4);
                break;
            case 0:
            case 1:
            case 2:
                scene->unk48 = 0;
                break;
            }
            break;
        }
    }
    func_ov022_0225fe4c();
    func_ov022_0225effc();
    return 0;
}
