typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    Unk_Card unk0;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bea3c(int player, int slot);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Card_GetAttack(int id);

int func_ov020_021be7f0(int player, int slot, int mode) {
    int id = func_ov020_021ca8b8(player, slot)->unk0.unk0_0;

    switch (id) {
    case 0x1472:
        if (slot >= 5 || func_ov020_021bea3c(player, slot)) {
            return 0x640;
        }
        break;
    case 0x172f:
        if (slot >= 5 || func_ov020_021bea3c(player, slot)) {
            return 0x708;
        }
        break;
    case 0x18c5:
        if (slot < 5 && mode != 1) {
            int count = Ov020_CountInGraveByExactId(player, 0xfbe);
            return count * 1000 + Ov020_CountInGraveByExactId(player, 0x18c5) * 1000;
        }
        break;
    }
    return Card_GetAttack(id);
}
