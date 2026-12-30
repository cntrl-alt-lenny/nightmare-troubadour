#include "game/ov020_battle.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int attackerCopy;
    int attackerCount;
    int targetCopy[5];
    int targetCount[5];
    int canAttack[5];
} AttackSnapshotView;

extern Ov020_02281ff4 data_ov020_02281ff4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);

void func_ov020_02232e70(AttackSnapshotView *snapshot) {
    int slot;

    snapshot->attackerCopy = func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->player +
            (func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->index << 1);
    snapshot->attackerCount = data_ov020_02281ff4[snapshot->attackerCopy].unk0_0;

    for (slot = 0; slot < 5; slot++) {
        int copy = func_ov020_021ca8b8(gOv020_Battle.other, slot)->player +
                (func_ov020_021ca8b8(gOv020_Battle.other, slot)->index << 1);

        snapshot->targetCopy[slot] = copy;
        snapshot->targetCount[slot] = data_ov020_02281ff4[copy].unk0_0;
        snapshot->canAttack[slot] = Ov020_CanAttackMonster(gOv020_Battle.player, gOv020_Battle.slot,
                gOv020_Battle.other, slot, 0);
    }
}
