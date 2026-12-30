#include "../game/ov020_prediction.h"
#include "../game/ov020_battle.h"

extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int func_ov020_021be914(int player, int slot);
extern int func_ov020_022475b8(int player, int slot, int otherSlot, int arg3);
extern void func_ov020_021b5a38(int apply, int arg1);
extern int func_ov020_021c23c8(int player, int cardId);
extern void func_ov020_021b4290(int apply, int arg1);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern void func_ov020_02247a14(int player, int slot, int otherSlot, Ov020AttackPrediction *out);
extern int Ov020_GetSlotDefense(int player, int slot);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

int func_ov020_022472c0(int player, int attacker, int arg2, Ov020AttackPrediction *out, int mandatory) {
    int slot;
    int replace;
    int opponent;
    int count;
    Ov020AttackPrediction candidate;
    Ov020Battle backup;

    if (Ov020_CanAttackDirectlyWithoutBlockers(player, attacker) || func_ov020_021be914(player, attacker)) {
        if (mandatory || func_ov020_022475b8(player, attacker, 5, arg2)) {
            backup = gOv020_Battle;
            opponent = 1 - player;
            gOv020_Battle.direct = 1;
            gOv020_Battle.player = player;
            gOv020_Battle.slot = attacker;
            gOv020_Battle.other = opponent;
            gOv020_Battle.otherSlot = 5;
            func_ov020_021b5a38(0, 1);
            for (count = func_ov020_021c23c8(opponent, 0x1381); count != 0; count--) {
                gOv020_Battle.sides[player].atk >>= 1;
            }
            func_ov020_021b4290(0, 1);
            out->unk4 = 1;
            out->unk20 = 0;
            out->unk24 = gOv020_Battle.damage[0].amount;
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
        if (!mandatory && !func_ov020_022475b8(player, attacker, slot, arg2)) {
            continue;
        }
        replace = 0;
        func_ov020_02247a14(player, attacker, slot, &candidate);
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
                if (Ov020_GetSlot(opponent, candidate.unk14)->faceUp == 0) {
                    replace = 1;
                } else if (Ov020_GetSlotDefense(opponent, candidate.unk14) >
                        Ov020_GetSlotDefense(opponent, out->unk14)) {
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
