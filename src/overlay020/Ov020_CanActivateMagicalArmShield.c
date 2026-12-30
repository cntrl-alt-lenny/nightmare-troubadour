typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    int player;
    u8 pad4[0x18];
    int slot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov020_CanActivateMagicalArmShield(Ov020Effect *effect) {
    if (effect->event != 0x12) {
        return 0;
    }
    if (gOv020_Battle.player == effect->player) {
        return 0;
    }
    if (Ov020_CountMonsters(effect->player) == 0) {
        return 0;
    }
    return Ov020_CountFreeMonsterZonesFor(effect, effect->player) != 0;
}
