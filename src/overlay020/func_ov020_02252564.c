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
extern int Ov020_CountMonsters(int player);

int func_ov020_02252564(Ov020Effect *effect) {
    if (data_ov020_0228104c[(1 - effect->player) & 1].lifePoints <= 1200) {
        return 1;
    }
    return Ov020_CountMonsters(effect->player) > 2;
}
