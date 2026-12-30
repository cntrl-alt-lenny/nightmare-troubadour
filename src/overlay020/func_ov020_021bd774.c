typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Unk_022821f4;

typedef struct {
    u16 unk0;
    u16 pad2[3];
} Unk_022821fa;

extern Unk_022821f4 data_ov020_022821f4[];
extern Unk_022821fa data_ov020_022821fa[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bd9a8(int player);

void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value) {
    int newIndex;
    u16 *tail;
    u16 index;
    u8 kind;
    u8 parameter;
    Unk_022821f4 *node;

    newIndex = func_ov020_021bd9a8(player);
    node = &data_ov020_022821f4[newIndex];
    tail = &func_ov020_021ca8b8(player, slot)->unk12;
    index = *tail;
    while (index != 0) {
        tail = &data_ov020_022821fa[index].unk0;
        index = data_ov020_022821fa[index].unk0;
    }
    *tail = newIndex;

    kind = kindAndParameter & 0xf;
    parameter = (kindAndParameter & 0xf0) >> 4;
    node->unk2 = kind;
    node->unk2_4 = parameter;
    node->unk0 = pair;
    node->unk4 = value;
    node->unk6 = 0;
}
