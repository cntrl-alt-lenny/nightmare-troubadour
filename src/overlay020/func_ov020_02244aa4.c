typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u8 pad4[8];
    int unkc;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_02244aa4(int player, int slot, int excludeConditional) {
    switch (func_ov020_021ca8b8(player, slot)->id) {
    case 0x1466:
    case 0x1522:
    case 0x1645:
    case 0x185c:
        return excludeConditional == 0;
    case 0x10a6:
    case 0x1281:
    case 0x1284:
    case 0x129a:
    case 0x12ac:
    case 0x1310:
    case 0x147c:
    case 0x14a4:
    case 0x14ac:
    case 0x1596:
    case 0x1598:
    case 0x1639:
    case 0x1657:
    case 0x172c:
    case 0x1770:
        return 1;
    case 0x134a:
    case 0x140e:
    case 0x17a6:
        return 1;
    }
    return 0;
}
