typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_CountFaceUpMonstersOfType(int player, int type);

int Ov020_CanActivateWithFaceUpDragon(Ov020Effect *effect) {
    return Ov020_CountFaceUpMonstersOfType(effect->player, 1) > 0;
}
