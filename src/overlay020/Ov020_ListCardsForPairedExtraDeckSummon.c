typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
    u8 pad1c[0x3bc];
    UnkCard unk3d8[0xfd];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281064[];

extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForPairedExtraDeckSummon(int player, int id) {
    u32 i;
    int other;

    switch (id) {
    case 0x1507:
        other = 0x1508;
        break;
    case 0x1508:
        other = 0x1507;
        break;
    }
    i = 0;
    if (data_ov020_02281064[player & 1].unk0 > i) {
        do {
            if (other == data_ov020_0228104c[player & 1].unk3d8[i].id) {
                func_ov020_022222b8(player, 12, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk18);
    }
}
