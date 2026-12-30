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
extern u32 Card_GetType(int id);
extern int func_ov020_021c0420(int player, int slot, int arg2);

int func_ov020_021bcd2c(int player, int slot, int sourceId, int sourcePlayer) {
    u16 index;
    int count = 0;

    if (Card_GetType(sourceId) == 0x16) {
        if (func_ov020_021c0420(player, slot, player != sourcePlayer) != 0) {
            return 0;
        }
    }
    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        Unk_022821f4 *node = &data_ov020_022821f4[index];
        u32 kind = node->unk2;
        u32 source = data_ov020_022821f4[index].unk0;

        index = node->unk6;
        if (kind >= 6 && kind <= 11) {
            u16 place = source;
            int fromPlayer = source & 0xff;
            int fromSlot = (place >> 8) & 0xff;
            int id = func_ov020_021ca8b8(fromPlayer, fromSlot)->unk0;

            if (sourcePlayer == fromPlayer) {
                if (((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 5) & 1) == 0 && id == sourceId) {
                    count++;
                }
            }
        }
    }
    return count;
}
