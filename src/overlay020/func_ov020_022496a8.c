typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
    u8 pad1C[0x28 - 0x1c];
} Ov020BattleSide;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
    Ov020BattleSide unk24[2];
    u8 pad74[0x78 - 0x74];
    int unk78;
    u8 pad7C[0x114 - 0x7c];
} Ov020Battle;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
} Ov020AttackPrediction;

extern Ov020Battle gOv020_Battle;

extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int func_ov020_021c0b0c(int player, int slot);
extern int func_ov020_022499a0(int player, int slot, int otherSlot, int arg3);
extern void func_ov020_021b7bd8(int apply, int arg1);
extern int func_ov020_021c45c8(int player, int cardId);
extern void func_ov020_021b6430(int apply, int arg1);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern void func_ov020_02249dfc(int player, int slot, int otherSlot, Ov020AttackPrediction *out);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

int func_ov020_022496a8(int player, int attacker, int arg2, Ov020AttackPrediction *out, int mandatory) {
    int slot;
    int replace;
    int opponent;
    int count;
    Ov020AttackPrediction candidate;
    Ov020Battle backup;

    if (Ov020_CanAttackDirectlyWithoutBlockers(player, attacker) || func_ov020_021c0b0c(player, attacker)) {
        if (mandatory || func_ov020_022499a0(player, attacker, 5, arg2)) {
            backup = gOv020_Battle;
            opponent = 1 - player;
            gOv020_Battle.unk8 = 1;
            gOv020_Battle.player = player;
            gOv020_Battle.slot = attacker;
            gOv020_Battle.other = opponent;
            gOv020_Battle.otherSlot = 5;
            func_ov020_021b7bd8(0, 1);
            for (count = func_ov020_021c45c8(opponent, 0x1381); count != 0; count--) {
                gOv020_Battle.unk24[player].unk18>>= 1;
            }
            func_ov020_021b6430(0, 1);
            out->unk4 = 1;
            out->unk20 = 0;
            out->unk24 = gOv020_Battle.unk78;
            out->unk10 = attacker;
            out->unk18 = 0;
            out->unk1C = 0;
            gOv020_Battle = backup;
            if (mandatory || out->unk24 > 0) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    opponent = 1 - player;
    out->unkC = 0;
    out->unk4 = 0;
    out->unk20 = 0;
    out->unk24 = -0x10000;
    for (slot = 0; slot < 5; slot++) {
        if (!Ov020_CanAttackMonster(player, attacker, opponent, slot, 1)) {
            continue;
        }
        if (!mandatory && !func_ov020_022499a0(player, attacker, slot, arg2)) {
            continue;
        }
        replace = 0;
        func_ov020_02249dfc(player, attacker, slot, &candidate);
        if (mandatory && out->unkC == 0) {
            replace = 1;
        }
        if (candidate.unkC > out->unkC) {
            replace = 1;
        }
        if (candidate.unkC == out->unkC) {
            if (candidate.unk24 > out->unk24) {
                replace = 1;
            } else if (candidate.unk24 == out->unk24) {
                if (func_ov020_021ca8b8(opponent, candidate.unk14)->unkC == 0) {
                    replace = 1;
                } else if (func_ov020_021c6fc0(opponent, candidate.unk14) >
                        func_ov020_021c6fc0(opponent, out->unk14)) {
                    replace = 1;
                }
            }
        }
        if (replace) {
            Ov020_CopyDuelBytes(out, &candidate, sizeof(candidate));
        }
    }
    if (mandatory || out->unkC != 0) {
        return 1;
    }
    return 0;
}
