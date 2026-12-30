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

extern int Card_IsMonster(int id);
extern int func_ov020_021be67c(int id, int attribute);
extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_02223a4c(int player, int unused, int idx) {
    int id = data_ov020_0228104c[player & 1].unk158[idx].id;

    if (Card_IsMonster(id) != 0) {
        if (func_ov020_021be67c(id, 3) != 0) {
            func_ov020_022222b8(player, 11, idx);
        }
    }
}
