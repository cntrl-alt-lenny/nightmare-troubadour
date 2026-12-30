typedef unsigned int u32;

typedef struct Portrait {
    char pad0[0x98];
    u32 unk98_0 : 8;
    u32 expression : 4;
    u32 unk98_12 : 20;
    u32 unk9c;
} Portrait; /* 0xa0 bytes */

extern Portrait data_ov000_0225d094[];
extern void Ov000_MovePortrait(Portrait *portrait, int x, int y, int frames);

int func_ov000_021c28f8(int *args) {
    Ov000_MovePortrait(&data_ov000_0225d094[args[1]], args[2] << 12, args[3] << 12, args[4]);
    return 1;
}
