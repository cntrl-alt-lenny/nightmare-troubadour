typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_ResolveExhaustingSpell(void) {
    int player;
    int slot;
    int i;

    for (i = 0; i < 2; i++) {
        player = data_ov020_0228204c.turnPlayer ^ i;
        for (slot = 0; slot <= 10; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                int counters = Ov020_GetSlotSpellCounterCount(player, slot);

                if (counters != 0) {
                    Ov020_QueueChangeCappedCounters(player, slot, -counters);
                }
            }
        }
    }
    return 0;
}
