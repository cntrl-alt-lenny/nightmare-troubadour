typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    char pad0[0x9b8];
    int unk9b8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern int Ov020_AiCountPriorityMonsterTargets(Ov020Effect *effect, int player, int unused);
extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02248f9c(int player, int slot);

int func_ov020_02251f78(Ov020Effect *effect) {
    if (!Ov020_CountFittingSlotsOf(effect, 1 - effect->player)) {
        return 0;
    }
    if (data_ov020_0228204c.unk9b8 == 4) {
        return 1;
    }
    if (Ov020_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0)) {
        return 1;
    }
    if (!Ov020_CanStillEnterBattlePhase(effect->player)) {
        return 1;
    }
    if (!func_ov020_02248f9c(effect->player, 0)) {
        return 1;
    }
    return 0;
}
