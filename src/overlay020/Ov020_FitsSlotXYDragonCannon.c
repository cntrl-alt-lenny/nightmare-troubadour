typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_IsTrapMonster(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotXYDragonCannon(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot < 5) {
        if (Ov020_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        return 0;
    }
    return func_ov020_021c0274(player, slot) != 0;
}
