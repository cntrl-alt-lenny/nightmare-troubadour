typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int func_ov020_021c05c8(int player, int slot, int unused);
extern int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);

int Ov020_FitsSlotMysticBox(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (player == effect->player) {
        if (func_ov020_021c05c8(player, slot, effect->id) == 0) {
            return 0;
        }
    } else {
        if (func_ov020_021c023c(effect, player, slot, 1) == 0) {
            return 0;
        }
    }
    return 1;
}
