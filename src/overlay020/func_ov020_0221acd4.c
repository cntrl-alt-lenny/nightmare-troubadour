typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
} Ov020Effect;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);

int func_ov020_0221acd4(Ov020Effect *effect) {
    int value;

    if (effect->unk2_12 != 2) {
        return 0;
    }
    value = Ov020_GetSlotEffectValue(effect->player, 11, effect->id);
    Ov020_QueueRemoveSlotEffect(effect->player, 11, effect->id, 0);
    if (value >= 0) {
        Ov020_AppendEffectChoice(effect, value & 0xff);
        Ov020_AppendEffectChoice(effect, ((u16)value >> 8) & 0xff);
    }
    return 1;
}
