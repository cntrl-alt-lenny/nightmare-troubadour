typedef unsigned int u32;

extern int func_ov020_021c2310(int player, int slot, int a);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int func_ov020_021bce40(int player, int slot, int sourceId);
extern int func_ov020_021bcadc(int player, int sourceId);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);

int func_ov020_02233034(int player, int slot) {
    int opponent;

    if (func_ov020_021c2310(player, slot, 0) == 0) {
        return 1;
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x15ff) != 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x1669) != 0) {
        return 0;
    }
    if (Ov020_IsCardActiveAt(player, slot, 0x16bf) != 0) {
        return 0;
    }
    if (Ov020_SlotHasEffectKind(player, slot, 0x16cb, 4) != 0) {
        return 0;
    }
    opponent = 1 - player;
    if (Ov020_SlotHasEffect(opponent, 0xb, 0x177a) != 0) {
        return 0;
    }
    if (func_ov020_021bce40(player, slot, 0x1561) != 0) {
        return 0;
    }
    if (func_ov020_021bce40(player, slot, 0x1852) != 0) {
        return 0;
    }
    if (func_ov020_021bcadc(opponent, 0x1318) != 0) {
        if (Ov020_IsUnaffectedBySpell(player, slot, 1) == 0) {
            return 0;
        }
    }
    return 1;
}
