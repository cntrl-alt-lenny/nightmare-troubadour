typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int func_ov020_021c006c(int side, int slot, int id, int sourceSlot, int check);

int Ov020_CanEffectDestroySlot(Ov020Effect *card, int side, int slot, int check) {
    return func_ov020_021c006c(side, slot, card->id, card->slot, check);
}
