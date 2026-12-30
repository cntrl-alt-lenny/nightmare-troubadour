typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021c5de4(int player);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);

int func_ov020_021c5ca0(int player) {
    Ov020CardWord temp;
    int i;
    Ov020CardWord *last;
    Ov020CardWord *pick;

    if (func_ov020_021c5de4(player) != 0) {
        return 0;
    }
    if (data_ov020_02281058[player & 1].unk0 < 2) {
        return 1;
    }
    i = data_ov020_02281058[player & 1].unk0 - 1;
    if (i > 0) {
        last = &data_ov020_0228104c[player & 1].hand[i];
        do {
            pick = &data_ov020_0228104c[player & 1].hand[Ov020_Random(i + 1)];
            func_ov020_021be670(&temp, pick);
            func_ov020_021be670(pick, last);
            func_ov020_021be670(last, &temp);
            i--;
            last--;
        } while (i > 0);
    }
    return 1;
}
