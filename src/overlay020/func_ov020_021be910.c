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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u32 Card_GetKind(int id);
extern int func_ov020_021be9b8(int player, int slot);

int func_ov020_021be910(int player, int slot) {
    int kind = Card_GetKind(func_ov020_021ca8b8(player, slot)->unk0);

    switch (kind) {
    case 0:
    case 9:
    case 13:
        return 1;
    case 14:
        return func_ov020_021be9b8(player, slot) == 0;
    default:
        return 0;
    }
}
