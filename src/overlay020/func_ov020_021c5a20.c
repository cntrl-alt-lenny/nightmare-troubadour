typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    char pad4[0x7c8];
} UnkCount;

typedef struct {
    int lifePoints;
    char pad4[0x10];
    u32 unk14;
    char pad18[0x3fc];
    Ov020CardWord unk414[0xee];
} UnkPlayer;

extern UnkCount data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021be634(Ov020CardWord *a, Ov020CardWord *b);
extern int func_ov020_021c5ab8(int player, int index);

int func_ov020_021c5a20(int player, Ov020CardWord *word) {
    int i;

    for (i = data_ov020_02281060[player & 1].unk0 - 1; i >= 0; i--) {
        if (func_ov020_021be634(&data_ov020_0228104c[player & 1].unk414[i], word) != 0) {
            return func_ov020_021c5ab8(player, i);
        }
    }
    return 0;
}
