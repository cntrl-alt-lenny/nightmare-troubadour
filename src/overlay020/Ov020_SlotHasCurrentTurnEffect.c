typedef unsigned short u16;

typedef struct Ov020Node {
    char pad0[4];
    u16 unk4;
} Ov020Node;

extern Ov020Node *func_ov020_021bc424(int player, int slot, int effectId);

int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId) {
    return func_ov020_021bc424(player, slot, effectId) != 0;
}
