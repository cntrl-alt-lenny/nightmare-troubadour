typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveBurstStreamOfDestruction(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (Card_HasSameName(func_ov020_021ca8b8(effect->player, i)->id, 0xfa7) != 0
            && Ov020_IsSlotUnaffectedByEffect(effect, effect->player, i) != 0) {
            Ov020_QueueAddSlotEffect(effect->player, i, effect->id, 1, 0);
        }
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return Ov020_ResolveDestroyFittingSlots(effect, previous);
}
