typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int func_ov020_021c2310(int player, int slot, int a);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);

int func_ov020_022331a0(int player) {
    int slot;

    if (data_ov020_0228204c.unk9B8 != 3) {
        if (Ov020_CanStillEnterBattlePhase(player) == 0) {
            return 1;
        }
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x15ff) != 0) {
        switch (Ov020_GetSlotEffectValue(1 - player, 0xb, 0x15ff)) {
        case -1:
        case 1:
            for (slot = 0; slot < 5; slot++) {
                if (func_ov020_021c2310(player, slot, 1) != 0) {
                    return 0;
                }
            }
            break;
        case 0:
            break;
        }
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x1669) != 0) {
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021c2310(player, slot, 1) != 0) {
                return 0;
            }
        }
    }
    for (slot = 0; slot < 5; slot++) {
        if (Ov020_IsCardActiveAt(player, slot, 0x16bf) != 0) {
            if (func_ov020_021c2310(player, slot, 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
