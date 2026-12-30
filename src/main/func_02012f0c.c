typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkStruct_020609c0;

extern const UnkStruct_020609c0 data_020609c0[];

unsigned int func_02012f0c(int level) {
    if (level == 0) {
        return 0;
    }
    if (level >= 99) {
        return 0;
    }
    return data_020609c0[level - 1].unk0;
}
