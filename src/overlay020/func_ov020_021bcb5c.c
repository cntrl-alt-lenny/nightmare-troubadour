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

typedef struct Ov020Node {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Ov020Node;

extern Ov020Node data_ov020_022821f4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot) {
    u16 index;

    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];
        u32 kind = node->unk2_0;

        index = node->unk6;
        if (kind >= 6) {
            int source = node->unk0;
            u8 side = source;
            u8 position = (u16)source >> 8;

            if (side == sourcePlayer && position == sourceSlot) {
                return kind;
            }
        }
    }
    return 0;
}
