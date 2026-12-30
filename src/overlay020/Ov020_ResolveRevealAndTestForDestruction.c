typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u32 Card_GetType(int id);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueWait(int threshold);

int Ov020_ResolveRevealAndTestForDestruction(Ov020Effect *effect) {
    int target;
    int wanted = 1;

    if (effect->id == 0x117b || effect->id == 0x12eb) {
        wanted = 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        int card = func_ov020_021ca8b8(player, slot)->id;

        if (card != 0) {
            if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                if (wanted == (Card_GetType(card) == 0x17)) {
                    Ov020_TryDestroySlot(effect, player, slot);
                }
                return 0;
            }
            func_ov020_021d5e88(player, slot, 1);
            func_ov020_021ddb08(player, card);
            Ov020_QueueWait(30);
            if (wanted == (Card_GetType(card) == 0x17)) {
                if (Ov020_TryDestroySlot(effect, player, slot) != 0) {
                    return 0;
                }
            }
            func_ov020_021d5e88(player, slot, 0);
        }
    }
    return 0;
}
