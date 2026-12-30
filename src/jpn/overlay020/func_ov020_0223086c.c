#include "../game/ov020_battle.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_02230a88(AttackSnapshot *snapshot);
extern int func_ov020_021c0048(int player, int slot, int mode);
extern int memcmp(const void *left, const void *right, unsigned int count);
extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int func_ov020_021be914(int player, int slot);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c0110(int player, int slot, int mode);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_02255098(int kind, int a, int b, int c);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int func_ov020_0223086c(int unusedPlayer) {
    AttackSnapshot current;
    int replay = 0;

    func_ov020_02230a88(&current);
    if (gOv020_Battle.snapshot.attackerCopy != current.attackerCopy ||
        gOv020_Battle.snapshot.attackerCount != current.attackerCount) {
        gOv020_Battle.direct = 0;
        data_ov020_0227f9cc.battleStepState = 0;
        data_ov020_0227f9cc.battleStep = 1;
        return 1;
    }
    if (func_ov020_021c0048(gOv020_Battle.player, gOv020_Battle.slot, 0) == 0) {
        replay = 1;
    }
    if (memcmp(&data_ov020_0227d370, &current, sizeof(current)) != 0) {
        replay = 1;
    }
    if (gOv020_Battle.direct != 0) {
        if (Ov020_CanAttackDirectlyWithoutBlockers(gOv020_Battle.player, gOv020_Battle.slot) == 0) {
            if (func_ov020_021be914(gOv020_Battle.player, gOv020_Battle.slot) == 0) {
                replay = 1;
            }
        }
    } else {
        if (Ov020_CanAttackMonster(gOv020_Battle.player, gOv020_Battle.slot, gOv020_Battle.other,
                gOv020_Battle.otherSlot, 0) == 0) {
            replay = 1;
        }
    }
    if (Ov020_SlotHasEffect(gOv020_Battle.other, 0xb, 0x177a) != 0) {
        replay = 1;
    }
    if (replay != 0) {
        if (func_ov020_021c0110(gOv020_Battle.player, gOv020_Battle.slot, 0) == 0) {
            Ov020_QueueCommand((gOv020_Battle.player != 0 ? 0x8000 : 0) | 0x1a, gOv020_Battle.slot, 1, 0);
            gOv020_Battle.direct = 0;
            data_ov020_0227f9cc.battleStepState = 0;
            data_ov020_0227f9cc.battleStep = 1;
            return 1;
        } else {
            gOv020_Battle.direct = 0;
            data_ov020_0227f9cc.battleStepState = 0;
            data_ov020_0227f9cc.battleStep = 2;
            gOv020_Battle.replay = 1;
            func_ov020_02255098(0xb, gOv020_Battle.slot, 1 - gOv020_Battle.player, -1);
            Ov020_QueueSetSlotFlag(gOv020_Battle.player, gOv020_Battle.slot, 0x14, 1);
            return 1;
        }
    }
    return 0;
}
