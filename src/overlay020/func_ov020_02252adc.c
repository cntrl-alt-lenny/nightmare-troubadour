typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_CountSpellsAndTraps(int a);

int func_ov020_02252adc(Ov020Effect *effect) {
    return Ov020_CountSpellsAndTraps(1 - effect->player) > 0;
}
