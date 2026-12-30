typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_022537b4(Ov020Effect *effect) {
    int lifePoints = data_ov020_0228104c[effect->player & 1].lifePoints;

    if (lifePoints > 4000) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) > 0;
}
