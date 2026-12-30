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

int func_ov020_021bcc18(int sourcePlayer, int sourceSlot, int player, int targetSlot) {
    u16 index;

    index = func_ov020_021ca8b8(player, targetSlot)->unk12;
    while (index != 0) {
        Unk_022821f4 *node = &data_ov020_022821f4[index];

        index = node->unk6;
        if (node->unk2 >= 10) {
            u32 source = node->unk0;
            u16 place = source;
            int side = source & 0xff;
            int slot = (place >> 8) & 0xff;

            if (side == sourcePlayer && slot == sourceSlot) {
                return 1;
            }
        }
    }
    return 0;
}
