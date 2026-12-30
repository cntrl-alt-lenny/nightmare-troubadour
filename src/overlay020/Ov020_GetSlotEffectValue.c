typedef unsigned short u16;

typedef struct Ov020Node {
    char pad0[4];
    u16 unk4;
} Ov020Node;

extern Ov020Node *func_ov020_021bc508(int player, int slot, int effectId);

int Ov020_GetSlotEffectValue(int player, int slot, int effectId) {
    Ov020Node *node = func_ov020_021bc508(player, slot, effectId);

    return node ? node->unk4 : -1;
}
