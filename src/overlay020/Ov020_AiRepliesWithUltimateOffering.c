typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountMonsters(int player);
extern int func_0202b314(int id);

int Ov020_AiRepliesWithUltimateOffering(Ov020Effect *effect, Ov020Effect *previous) {
    u32 i;
    u32 count;

    if (previous != 0) {
        return 0;
    }
    switch (effect->event) {
    case 0x12:
    case 0x13:
        if (Ov020_CountMonsters(effect->player) == 0) {
            return 1;
        }
        break;
    case 0x17:
        count = data_ov020_02281058[effect->player & 1].unk0;
        for (i = 0; i < count; i++) {
            if (func_0202b314(data_ov020_0228104c[effect->player & 1].unk158[i].id) != 0) {
                return 1;
            }
            count = data_ov020_0228104c[effect->player & 1].unkC;
        }
        break;
    }
    return 0;
}
