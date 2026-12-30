typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveSoulExchange(Ov020Effect *effect) {
    Ov020_QueueSetPlayerFlag(effect->player, 0x12, 1);
    if (effect->unk4_2) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);

        Ov020_QueueAddSlotEffect(target & 0xff, ((u16)target >> 8) & 0xff, effect->id, 1,
                effect->player);
    }
    return 0;
}
