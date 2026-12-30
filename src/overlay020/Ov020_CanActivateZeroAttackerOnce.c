typedef unsigned char u8;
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

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_CanActivateZeroAttackerOnce(Ov020Effect *effect) {
    if (effect->event != 0xd) {
        return 0;
    }
    if (func_ov020_021bc208(effect->player, effect->slot, 0x1119, 3) != 0) {
        return 0;
    }
    if (gOv020_Battle.player == 1 - effect->player && gOv020_Battle.other == effect->player &&
            gOv020_Battle.otherSlot == effect->slot) {
        if (func_ov020_021c0274(gOv020_Battle.player, gOv020_Battle.slot) != 0) {
            return 1;
        }
    }
    return 0;
}
