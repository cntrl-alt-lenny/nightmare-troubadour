typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);

int func_ov020_02255178(Ov020Effect *effect) {
    return Ov020_CountSpellsAndTrapsWithFilters(1 - effect->player, 1, 0, 1) > 0;
}
