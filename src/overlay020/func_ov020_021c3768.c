typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int func_ov020_021c3768(int tributingPlayer, int player, int slot) {
    switch (func_ov020_021ca8b8(player, slot)->unk0) {
    case 0x1422:
    case 0x14f8:
    case 0x14f9:
    case 0x154f:
    case 0x1550:
    case 0x1551:
    case 0x1670:
    case 0x1671:
    case 0x1672:
        return 0;
    }
    return Ov020_CanTribute(tributingPlayer, player, slot);
}
