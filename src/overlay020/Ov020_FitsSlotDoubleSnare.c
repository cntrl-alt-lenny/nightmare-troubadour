typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_02029f14(int id);
extern int Card_IsMonster(int id);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);

int Ov020_FitsSlotDoubleSnare(Ov020Effect *effect, int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->id;

    if (id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_02029f14(id) == 0) {
        return 0;
    }
    if (Card_IsMonster(id) != 0) {
        if (slot >= 5) {
            return 0;
        }
    } else if (slot < 5) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return func_ov020_021c023c(effect, player, slot, 0) != 0;
}
