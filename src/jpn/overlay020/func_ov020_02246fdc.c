#include "../game/ov020_prediction.h"
#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int func_ov020_021c0048(int player, int slot, int mode);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_022472c0(int player, int attacker, int arg2, Ov020AttackPrediction *out, int mandatory);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

int func_ov020_02246fdc(int player, int mandatory) {
    int slots[5];
    Ov020AttackPrediction attack;
    Ov020AttackPrediction forced;
    int count = 0;
    int attacker;
    int forcedAttacker;
    int best;
    u32 score;
    u32 bestScore;
    int i;
    int j;
    int value;
    int rank;
    int slot;

    data_ov020_0227d1d8.unk40 = 0;
    data_ov020_0227d1d8.unk3c = 0;
    data_ov020_0227d1d8.unk58 = 0;
    data_ov020_0227d1d8.unk5C = 0;
    data_ov020_0227d1d8.unk50 = 0;
    data_ov020_0227d1d8.unk54 = 0;

    for (i = 0; i < 5; i++) {
        if (func_ov020_021c0048(player, i, 1) != 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }

    for (i = 0; i < count - 1; i++) {
        best = i;
        bestScore = 0xffffffff;
        for (j = i; j < count; j++) {
            slot = slots[j];
            value = Ov020_GetSlotAttack(player, slot);
            rank = 2;
            switch (Ov020_GetSlot(player, slot)->card.id) {
            case 0x147d:
            case 0x1641:
                rank--;
                break;
            case 0x11cd:
            case 0x128f:
            case 0x12a0:
                rank++;
                break;
            }
            score = (u16)value | ((u16)rank << 16);
            if (score < bestScore) {
                bestScore = score;
                best = j;
            }
        }
        slot = slots[i];
        slots[i] = slots[best];
        slots[best] = slot;
    }

    for (i = 0; i < count; i++) {
        attacker = slots[i];
        Ov020_GetSlotAttack(player, attacker);
        if (func_ov020_022472c0(player, attacker, 1, &attack, 0) != 0) {
            Ov020_CopyDuelBytes(&data_ov020_0227d210, &attack, sizeof(attack));
            data_ov020_0227d1d8.unk40 = 1;
            return 1;
        }
    }

    if (mandatory != 0) {
        for (i = count - 1; i >= 0; i--) {
            forcedAttacker = slots[i];
            Ov020_GetSlotAttack(player, forcedAttacker);
            if (func_ov020_022472c0(player, forcedAttacker, 1, &forced, 1) != 0) {
                Ov020_CopyDuelBytes(&data_ov020_0227d210, &forced, sizeof(forced));
                data_ov020_0227d1d8.unk40 = 1;
                return 1;
            }
        }
    }
    return 0;
}
