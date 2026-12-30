typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

extern int Ov020_CountActiveCards(int id);
extern int Ov020_HasDiscardCostCards(int player, int count, int copy, int unk3, int unk4);

int Ov020_CanActivateDarknessApproaches(Ov020Effect *effect) {
    if (Ov020_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    return Ov020_HasDiscardCostCards(effect->player, 2, effect->copy, 0, 0) != 0;
}
