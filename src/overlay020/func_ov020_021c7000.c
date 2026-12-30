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
extern u32 Card_GetIcon(int id);
extern int func_ov020_021c98ec(int player, int slot, int otherPlayer, int otherSlot);
extern int func_ov020_021c7238(int player, int slot, int otherPlayer, int otherSlot);

int func_ov020_021c7000(int player, int slot, int otherPlayer, int otherSlot) {
    u16 index = func_ov020_021ca8b8(player, slot)->unk12;

    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];
        int sourceSlot;
        int pair = data_ov020_022821f4[index].unk0;
        int sourcePlayer = (u8)pair;

        sourceSlot = (u8)((u16)pair >> 8);
        index = node->unk6;
        switch (node->unk2_0) {
        case 10:
        case 11:
        case 12:
        case 13:
            if (otherPlayer == sourcePlayer && otherSlot == sourceSlot) {
                return 1;
            }
            break;
        case 6:
        case 7:
            if (otherPlayer == sourcePlayer && otherSlot == sourceSlot) {
                switch (func_ov020_021ca8b8(sourcePlayer, sourceSlot)->unk0) {
                case 0x1280:
                case 0x128a:
                case 0x1743:
                    return 4;
                case 0xff9:
                    return 5;
                }
                if (Card_GetIcon(func_ov020_021ca8b8(sourcePlayer, sourceSlot)->unk0) == 4) {
                    return 2;
                }
                return 6;
            }
            break;
        }
    }
    if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
        if (otherSlot == 10 && slot <= 4 && func_ov020_021ca8b8(otherPlayer, otherSlot)->unkC != 0) {
            if (func_ov020_021c98ec(otherPlayer, otherSlot, player, slot) != 0) {
                return 3;
            }
        }
        if (func_ov020_021c7238(player, slot, otherPlayer, otherSlot) != 0) {
            return 5;
        }
    }
    return 0;
}
