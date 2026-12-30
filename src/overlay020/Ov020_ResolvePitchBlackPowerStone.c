typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_ResolvePitchBlackPowerStone(Ov020Effect *effect) {
    int target;
    int player;
    int slot;

    if (effect->targets[2] == 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueChangeCappedCounters(effect->player, effect->slot, -1);
            Ov020_QueueChangeCappedCounters(player, slot, 1);
        }
    }
    return 0;
}
