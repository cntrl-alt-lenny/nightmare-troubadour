typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    UnkCard card;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x59c];
    u32 unk59c;
    int unk5a0;
    u8 pad5a4[0xc];
    int unk5b0[1];
} UnkState;

extern UnkPlayer data_ov020_0228104c[];
extern UnkState data_ov020_02280274;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c2c04(int player, int slot);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_02218d88(int card);
extern int func_0202a3b0(int id);
extern int Ov020_FindFreeMonsterZone(int player);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_02218af0(int player, int area, int index) {
    int id;
    int copy;
    int slot = area + index;
    u32 i;

    if (slot <= 4) {
        id = func_ov020_021ca8b8(player, slot)->card.id;
        copy = func_ov020_021ca8b8(player, slot)->card.player +
               func_ov020_021ca8b8(player, slot)->card.index * 2;
        if (func_ov020_021c2c04(player, slot) != 0) {
            return 0;
        }
    } else if (area == 0xb) {
        id = data_ov020_0228104c[player & 1].unk158[index].id;
        copy = data_ov020_0228104c[player & 1].unk158[index].player +
               data_ov020_0228104c[player & 1].unk158[index].index * 2;
        if (Ov020_IsCardProhibited(id, copy) != 0) {
            return 0;
        }
    } else {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (func_ov020_02218d88(id) == 0) {
        if (func_0202a3b0(id) == 0) {
            return 0;
        }
        if (slot <= 4 && ((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) != 0) {
            return 0;
        }
        if (data_ov020_02280274.unk5a0 != 0) {
            return 0;
        }
    }
    for (i = 0; i < data_ov020_02280274.unk59c; i++) {
        if (copy == data_ov020_02280274.unk5b0[i]) {
            return 0;
        }
    }
    if (Ov020_FindFreeMonsterZone(player) < 0 && data_ov020_02280274.unk59c == 0) {
        if (slot > 4) {
            return 0;
        }
        if (func_ov020_021c3a58(player, slot) == 0) {
            return 0;
        }
    }
    return 0x800;
}
