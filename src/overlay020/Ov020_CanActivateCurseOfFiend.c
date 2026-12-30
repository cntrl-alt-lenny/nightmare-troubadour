typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9b4[4];
    int phase;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int func_ov020_021bdc34(int player, int copy);
extern int Ov020_CountMonsters(int player);

int Ov020_CanActivateCurseOfFiend(Ov020Effect *effect) {
    if (data_ov020_0228204c.phase != 1) {
        return 0;
    }
    if (data_ov020_0228204c.turnPlayer != effect->player) {
        return 0;
    }
    if (func_ov020_021bdc34(effect->player, effect->copy) >= 0) {
        return 0;
    }
    if (Ov020_CountMonsters(effect->player) > 0) {
        return 1;
    }
    return Ov020_CountMonsters(1 - effect->player) > 0 ? 1 : 0;
}
