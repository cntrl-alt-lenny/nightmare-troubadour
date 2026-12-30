typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 card;
    u16 player : 1;
} Ov020Effect;

typedef struct {
    int lifePoints;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];

int Ov020_CanActivateMeteorOfDestruction(Ov020Effect *effect) {
    return gOv020_Duel[(1 - effect->player) & 1].lifePoints > 3000;
}
