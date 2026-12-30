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
extern int Card_IsMonster(int id);

int func_ov020_021bce80(int player, int slot, int sourceId, int mask) {
    u16 index;
    int count = 0;

    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        Unk_022821f4 *node = &data_ov020_022821f4[index];

        index = node->unk6;
        if (node->unk2 >= 6 && node->unk2 <= 11) {
            u32 source = node->unk0;
            u16 place = source;
            int fromPlayer = source & 0xff;
            int fromSlot = (place >> 8) & 0xff;
            int id = func_ov020_021ca8b8(fromPlayer, fromSlot)->unk0;

            if (id != sourceId) {
                continue;
            }
            if ((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 5) & 1) {
                continue;
            }
            if ((mask & ((player != fromPlayer) + 1)) > 0) {
                if (Card_GetType(id) == 0x16) {
                    continue;
                }
                if (fromSlot >= 5 && fromSlot <= 10 && Card_IsMonster(id) != 0) {
                    continue;
                }
            }
            count++;
        }
    }
    return count;
}
