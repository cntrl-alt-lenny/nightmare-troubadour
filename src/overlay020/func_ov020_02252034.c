typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_021c1980(int player, int slot, int mode);
extern int Ov020_CountMonsters(int player);

int func_ov020_02252034(Ov020Effect *effect) {
    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (func_ov020_021c1980(effect->player, effect->slot, 1) == 0) {
        return 0;
    }
    if (Ov020_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return data_ov020_0228104c[(1 - effect->player) & 1].lifePoints < 2000;
}
