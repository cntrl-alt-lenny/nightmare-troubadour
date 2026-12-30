typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);

int func_ov020_021f244c(Ov020Effect *effect) {
    return Ov020_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
