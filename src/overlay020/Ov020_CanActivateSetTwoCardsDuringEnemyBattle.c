typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9b4[4];
    int phase;
} Unk_0228204c;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_0228105c[];
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_CanSpecialSummon(int player);

int Ov020_CanActivateSetTwoCardsDuringEnemyBattle(Ov020Effect *effect) {
    if (data_ov020_0228204c.turnPlayer == effect->player) {
        return 0;
    }
    if (data_ov020_0228204c.phase != 3) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, effect->player) < 2) {
        return 0;
    }
    if (data_ov020_0228105c[effect->player & 1].unk0 < 2) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
