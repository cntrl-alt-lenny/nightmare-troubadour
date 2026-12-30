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

extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int Ov020_CanActivateSetSelfFaceDown(Ov020Effect *effect) {
    if (Ov020_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(effect->player, effect->slot, 0x152a) == 0;
}
