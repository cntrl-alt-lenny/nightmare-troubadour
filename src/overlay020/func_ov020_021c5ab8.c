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
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);

int func_ov020_021c5ab8(int player, int index) {
    player &= 1;
    if (index < data_ov020_02281060[player].unk0) {
        data_ov020_02281060[player].unk0--;
        if (index < data_ov020_02281060[player].unk0) {
            do {
                func_ov020_021be670(&data_ov020_0228104c[player].unk414[index],
                                    &data_ov020_0228104c[player].unk414[index + 1]);
                index++;
            } while (index < data_ov020_0228104c[player].unk14);
        }
        return 1;
    }
    return 0;
}
