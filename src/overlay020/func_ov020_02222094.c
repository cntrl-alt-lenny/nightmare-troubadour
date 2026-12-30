typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x148];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern UnkCard data_ov020_0227e068[];

extern int Ov020_IsCardProhibited(int id, int a);

int func_ov020_02222094(int player, int idx) {
    u32 i = 0;

    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            int id = data_ov020_0228104c[player & 1].unk158[i].unk0_0;
            int otherId = data_ov020_0227e068[idx].unk0_0;

            if (otherId == id &&!Ov020_IsCardProhibited(id, -1)) {
                return 1;
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unkC);
    }
    return 0;
}
