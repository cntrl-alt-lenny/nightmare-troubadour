typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
/* Empty parameter list: the definition takes three parameters, but this caller also passes a fourth, 5. */
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);

int func_ov020_021bea3c(int player, int slot) {
    switch (func_ov020_021ca8b8(player, slot)->unk0) {
    case 0x1472:
    case 0x1636:
    case 0x172f:
    case 0x1809:
        if (func_ov020_021bc208(player, slot, 0x1472, 5) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}
