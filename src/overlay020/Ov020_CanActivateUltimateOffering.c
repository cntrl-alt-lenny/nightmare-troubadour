typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[4];
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_0223cbec(int player, int copy);

int Ov020_CanActivateUltimateOffering(Ov020Effect *effect, int unused) {
    int allowedPhase;
    u32 i;

    if (data_ov020_0228204c.unk9B0 == effect->player) {
        allowedPhase = data_ov020_0228204c.unk9B8 == 2 || data_ov020_0228204c.unk9B8 == 4;
    } else {
        allowedPhase = data_ov020_0228204c.unk9B8 == 3;
    }
    if (allowedPhase) {
        i = 0;
        if (i < data_ov020_02281058[effect->player & 1].unk0) {
            do {
                if (func_ov020_0223cbec(effect->player,
                        data_ov020_0228104c[effect->player & 1].hand[i].player +
                        data_ov020_0228104c[effect->player & 1].hand[i].index * 2)) {
                    return 2;
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].handCount);
        }
    }
    return effect->unk2_12 != 3;
}
