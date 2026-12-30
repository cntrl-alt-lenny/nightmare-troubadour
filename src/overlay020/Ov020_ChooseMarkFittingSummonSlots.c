typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u8 pad4[4];
    u16 targets[6];
} Ov020Effect;

extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

void Ov020_ChooseMarkFittingSummonSlots(Ov020Effect *effect) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_EffectFitsSlot(effect, player, slot) != 0) {
                Ov020_QueueAddSlotEffect(player, slot, (u8)effect->player | ((u8)effect->slot << 8), 8, 0);
            }
        }
    }
    effect->targets[0] = 1;
}
