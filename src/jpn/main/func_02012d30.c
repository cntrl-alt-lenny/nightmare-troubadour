typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkStruct_020609c0;

extern const UnkStruct_020609c0 data_0205fc94[];

unsigned int func_02012d30(int level) {
    if (level == 0) {
        return 0;
    }
    /* The original indexes the second halfword by a doubled index. */
    return ((const u16 *)data_0205fc94)[(level - 1) * 2 + 1];
}
