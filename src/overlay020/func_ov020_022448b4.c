typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern unsigned int Ov020_Random(unsigned int upperBound);

int func_ov020_022448b4(int player, int (*accepts)(int player, int slot, int index)) {
    int i;
    int count = 0;
    int other = 1 - player;
    int skip;

    i = 0;
    if (i < data_ov020_02281058[other & 1].unk0) {
        do {
            if (accepts(other, 11, i)) {
                count++;
            }
            i++;
        } while (i < data_ov020_0228104c[other & 1].unkC);
    }
    skip = Ov020_Random(count);
    i = 0;
    if (i < data_ov020_02281058[other & 1].unk0) {
        do {
            if (accepts(other, 11, i)) {
                if (skip-- == 0) {
                    return i;
                }
            }
            i++;
        } while (i < data_ov020_0228104c[other & 1].unkC);
    }
    return -1;
}
