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
extern int Ov020_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot);

int Ov020_FitsSlotCardAttachedToMonster(Ov020Effect *effect, int player, int slot) {
    int side;
    int monsterSlot;

    if (Ov020_GetSlot(player, slot)->id == 0) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        for (monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
            if (Ov020_GetSlot(side, monsterSlot)->id != 0) {
                if (Ov020_HasAttachmentFromSlot(player, slot, side, monsterSlot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
