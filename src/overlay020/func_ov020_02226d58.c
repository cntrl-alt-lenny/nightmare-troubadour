typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_02226d58(int player, int unused, int idx) {
    if (data_ov020_0228104c[player & 1].unk158[idx].id == 0x1121) {
        func_ov020_022222b8(player, 11, idx);
    }
}
