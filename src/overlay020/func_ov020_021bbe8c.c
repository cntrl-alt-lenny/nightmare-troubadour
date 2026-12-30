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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021bbe8c(Ov020Node *node, int a) {
    int source = node->unk0;
    int player = (u8)source;
    int slot = (u8)((u16)source >> 8);

    switch (node->unk2_0) {
    case 10:
    case 11:
    case 12:
    case 13:
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
            return 1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        switch (func_ov020_021ca8b8(player, slot)->unk0) {
        case 0x1103:
        case 0x137d:
        case 0x17b7:
            if (!((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1)) {
                return a > 0;
            }
            break;
        case 0x1243:
        case 0x13f0:
        case 0x14b2:
        case 0x14fc:
        case 0x16a2:
            if (!((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1)) {
                return a >= 0;
            }
            break;
        }
        break;
    }
    return 0;
}
