typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_GetEquippedSlot(int player, int slot);
extern void Ov020_TributeOwnSlot(int player, int slot);

int func_ov020_021eca20(Ov020Effect *effect) {
    int packed = Ov020_GetEquippedSlot(effect->player, effect->slot);

    Ov020_TributeOwnSlot(effect->player, effect->slot);
    Ov020_TributeOwnSlot(packed & 0xff, ((u16)packed >> 8) & 0xff);
    return 1;
}
