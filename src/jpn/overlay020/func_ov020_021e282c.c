#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);
extern int func_ov020_021c4a50(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Card_IsUnion(int id);
extern int func_ov020_021c4a60(int player, int slot);
extern int func_ov020_021bf788(int player, int slot, int mode);
extern int Card_IsMonster(int id);
extern int Card_IsArchfiend(int id);
extern int func_ov020_021bc718(int player, int slot);
extern int Card_IsToken(int id);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Card_IsNinja(int id);
extern int func_ov020_021bef58(int player, int slot);

int func_ov020_021e282c(Ov020Effect *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x1475:
        if (id == 0xfbc) {
            return 1;
        }
        if (func_ov020_021c4a50(player, slot) == 0x13) {
            return 1;
        }
        break;
    case 0x14fc:
        return id == 0x1414;
    case 0x157a:
        if (func_ov020_021c4a50(player, slot) == 7 && Ov020_GetSlotAttack(player, slot) <= 500) {
            return 1;
        }
        return 0;
    case 0x15f7:
        return Card_IsUnion(id);
    case 0x15ff:
        if (func_ov020_021c4a50(player, slot) == 0x12 && func_ov020_021c4a60(player, slot) >= 7 &&
                func_ov020_021bf788(player, slot, 1) != 0) {
            return 1;
        }
        return 0;
    case 0x16a2:
        if (Card_IsMonster(id) != 0 && Card_IsArchfiend(id) != 0) {
            return 1;
        }
        return 0;
    case 0x179f:
        if (func_ov020_021bc718(player, slot) != 0 && Card_IsToken(id) == 0 &&
                Ov020_CanTribute(player, player, slot) != 0) {
            return 1;
        }
        return 0;
    case 0x17b8:
        if (func_ov020_021bc718(player, slot) != 0 && func_ov020_021c4a60(player, slot) <= 2 &&
                Card_IsToken(id) == 0 && Ov020_CanTribute(player, player, slot) != 0) {
            return 1;
        }
        return 0;
    case 0x17f6:
        return id == 0xff8;
    case 0x17ff:
        return Card_IsNinja(id);
    case 0x1819:
        if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
            return 0;
        }
        return func_ov020_021c4a50(player, slot) == 0x12;
    case 0x1889:
        return func_ov020_021c4a50(player, slot) == 0xb;
    case 0x1890: {
        int i;
        for (i = 0; i <= 4; i++) {
            if (i == slot) {
                continue;
            }
            if (Ov020_GetSlot(player, i)->card.id != 0 && Ov020_GetSlot(player, i)->faceUp != 0 &&
                    Ov020_GetSlot(player, i)->battlePosition == 0) {
                return 1;
            }
        }
        return 0;
    }
    case 0x1893:
        if (func_ov020_021c4a50(player, slot) == 2 && Ov020_GetSlotAttack(player, slot) <= 2000 &&
                func_ov020_021bef58(player, slot) != 0) {
            return 1;
        }
        return 0;
    case 0x18cb:
        return func_ov020_021c4a60(player, slot) < effect->targets[2];
    }
    return 0;
}
