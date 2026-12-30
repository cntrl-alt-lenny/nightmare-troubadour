typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 0x4];
} UnkPlayer;

extern UnkState gOv020_Chain;
extern UnkPlayer gOv020_Duel[];

extern int func_ov020_021eea6c(Ov020Effect *effect);
extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_021e9fa0(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int func_ov020_021eba98(Ov020Effect *effect, Ov020Effect *previous) {
    int result;

    if (gOv020_Chain.startState == 0 && func_ov020_021eea6c(effect) != 0) {
        Ov020_ShowPrompt(effect->player, 0x107);
        return -1;
    }
    result = func_ov020_021e9fa0(effect, previous);
    if (result == 1 && effect->targets[2] == 2) {
        effect->targets[0] = gOv020_Duel[effect->player & 1].lifePoints - 1;
        Ov020_QueueLoseLifePointsAsCost(effect->player,
            gOv020_Duel[effect->player & 1].lifePoints - 1);
    }
    return result;
}
