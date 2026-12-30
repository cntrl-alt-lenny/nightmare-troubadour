typedef struct Ov020Effect Ov020Effect;

typedef struct {
    int player;
    int other;
    int pad8[6];
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int func_ov020_02207dac(Ov020Effect *effect) {
    Ov020_DestroySlot(effect, gOv020_Battle.other, gOv020_Battle.otherSlot);
    return 0;
}
