typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkStruct_020609c0;

extern const UnkStruct_020609c0 data_0205fcd4[];

unsigned int func_02012d4c(int level) {
    if (level == 0) {
        return 0;
    }
    if (level >= 99) {
        return 0;
    }
    return data_0205fcd4[level - 1].unk0;
}
