typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern u32 Card_GetType(int id);
extern int func_0202af8c(int card);
extern int func_0202ab44(int card);

int func_ov020_022036a8(int player, int slot, int index) {
    if (player == data_ov020_02280274.unk484->player && slot == 11) {
        int id = data_ov020_0228104c[player & 1].unk158[index].id;

        if (Card_GetType(id) == 1 && func_0202af8c(id) == 0 && func_0202ab44(id) != 0) {
            return 0x800;
        }
    }
    return 0;
}
