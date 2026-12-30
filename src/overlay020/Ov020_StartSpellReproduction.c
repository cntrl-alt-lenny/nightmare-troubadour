typedef unsigned short u16;

typedef struct Ov020Effect {
    u16 unk0;
    u16 player : 1;
} Ov020Effect;

extern int func_ov020_021ed7c4(Ov020Effect *effect);
extern void Ov020_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov020_StartSpellReproduction(Ov020Effect *effect) {
    int count = func_ov020_021ed7c4(effect);
    if (count > 0) {
        Ov020_RequestSendHandAsCost(effect->player, count, 0, 1);
    }
    return 1;
}
