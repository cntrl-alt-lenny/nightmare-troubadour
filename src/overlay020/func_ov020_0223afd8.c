typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
    u8 padA08[0x50];
    int unkA58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_021b8808(int text, int low, int high);

int func_ov020_0223afd8(int player, int effectId, int amount) {
    switch (data_ov020_0228204c.unkA58) {
    case 0:
        data_ov020_0228204c.unkA58++;
        return 0;
    case 1:
        switch (effectId) {
        case 0x14be:
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0228204c.unkA04 = amount;
            } else {
                func_ov020_021b8808(0x12d, 0x12f, amount);
            }
            break;
        case 0x159a:
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0228204c.unkA04 = Ov020_Random(4) + 4;
            } else {
                func_ov020_021b8808(0x118, 0x130, 12);
            }
            break;
        case 0x1766:
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0228204c.unkA04 = 1;
            } else {
                func_ov020_021b8808(0x12d, 0x12e, (data_ov020_0228104c[player & 1].unk0 - 1) / 1000);
            }
            break;
        }
        data_ov020_0228204c.unkA58++;
        return 0;
    default:
        data_ov020_02282a4c.unk6c = data_ov020_0228204c.unkA04;
        return 1;
    }
}
