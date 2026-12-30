typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot);
extern int func_ov020_02235b28(void);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int func_ov020_0222d920(int turnPlayer) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (func_ov020_021ca8b8(player, slot)->id == 0x13f9) {
                Ov020_QueueRemoveLinksFromSlotToMonsters(player, slot);
            }
        }
    }
    if (func_ov020_02235b28() == 0) {
        Ov020_QueueSetPlayerFlag(turnPlayer, 0x12, 1);
    }
    return 1;
}
