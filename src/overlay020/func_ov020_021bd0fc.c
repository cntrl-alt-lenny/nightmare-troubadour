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

extern Unk_022821f4 data_ov020_022821f4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

void func_ov020_021bd0fc(int player, int slot, int index, int kind, int value) {
    Unk_022821f4 *node = &data_ov020_022821f4[index];

    if (node->unk2 == 0) {
        node->unk0 = 0;
    } else if (node->unk2 >= 6 && kind < 6) {
        u32 source = node->unk0;
        u16 place = source;

        node->unk0 = func_ov020_021ca8b8(source & 0xff, (place >> 8) & 0xff)->unk0;
    }
    node->unk2 = (u16)kind;
    node->unk4 = value;
}
