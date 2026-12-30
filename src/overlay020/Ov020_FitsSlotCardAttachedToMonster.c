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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bcc18(int sourcePlayer, int sourceSlot, int player, int targetSlot);

int Ov020_FitsSlotCardAttachedToMonster(Ov020Effect *effect, int player, int slot) {
    int side;
    int monsterSlot;

    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        for (monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
            if (func_ov020_021ca8b8(side, monsterSlot)->id != 0) {
                if (func_ov020_021bcc18(player, slot, side, monsterSlot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
