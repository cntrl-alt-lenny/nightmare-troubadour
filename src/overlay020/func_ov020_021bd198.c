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
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Unk_022821f4;

extern Unk_022821f4 data_ov020_022821f4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bd8d4(int index);
extern void func_ov020_021bd6a4(int player, int slot, u16 effect, int all);

void func_ov020_021bd198(int player, int slot) {
    Unk_021ca8b8 *entry;
    int index;
    int next;
    int id;
    int j;
    int i;

    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return;
    }
    entry = func_ov020_021ca8b8(player, slot);
    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        Unk_022821f4 *node = &data_ov020_022821f4[index];

        next = node->unk6;
        switch (node->unk2) {
        case 2:
        case 3:
        case 7:
        case 9:
            func_ov020_021bd8d4(index);
            break;
        }
        index = next;
    }
    id = func_ov020_021ca8b8(player, slot)->unk0;
    if (id == 0x1343 || id == 0x1743) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                func_ov020_021bd6a4(i, j, (u8)player | ((u8)slot << 8), 1);
            }
        }
    }
    entry->unk10 = 0;
    func_ov020_021ca8b8(player, slot)->unk14 &= ~0x10;
}
