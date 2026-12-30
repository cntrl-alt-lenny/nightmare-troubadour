typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
} Ov020Effect;

extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int func_ov020_0220ee10(Ov020Effect *effect) {
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 4, 1);
    return 0;
}
