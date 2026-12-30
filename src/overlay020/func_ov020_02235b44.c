#include "game/ov020_list_actions.h"
#include "game/ov020_turn_view.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern int func_ov020_02235e90(int player);
extern int func_ov020_02235e28(int player);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_RunBattleStep(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02235b44(void) {
    int player = data_ov020_0228204c.turnPlayer;
    int defenderSlot;
    int attackerSlot;
    int other;

    switch (data_ov020_0228204c.unk9f8) {
    case 0:
        data_ov020_0228204c.unk9bc = data_ov020_0228204c.phase;
        data_ov020_0228204c.unk9f8++;
        return 0;
    case 1:
        if (Ov020_CountFreeMonsterZones(player) == 0) {
            return 1;
        }
        if (Ov020_CanSpecialSummon(player) == 0) {
            return 1;
        }
        if (Ov020_CountListableCards(player, 0x151e, 0) == 0) {
            return 1;
        }
        Ov020_ShowPrompt(player, 0x11d);
        data_ov020_0228204c.unk9f8++;
        return 0;
    case 2:
        Ov020_OpenCardList(player, 6, 0x151e, 0);
        data_ov020_0228204c.unk9f8++;
        return 0;
    case 3:
        func_ov020_02241118(player, Ov020_GetChosenListCard(), 1, 0, 0x151e << 16);
        data_ov020_0228204c.unk9f8++;
        return 0;
    case 4:
        attackerSlot = func_ov020_02235e90(player);
        other = 1 - player;
        defenderSlot = func_ov020_02235e28(other);
        if (attackerSlot >= 0 && defenderSlot >= 0 && func_ov020_021c2248(player, attackerSlot, 1) != 0 &&
            Ov020_CanAttackMonster(player, attackerSlot, other, defenderSlot, 1) != 0) {
            data_ov020_0228204c.unk9f8++;
            return 0;
        }
        return 1;
    case 5:
        if (data_ov020_0228204c.unk9bc == 3) {
            data_ov020_0228204c.battleStep = 1;
            data_ov020_0228204c.battleStepState = 0;
        }
        Ov020_QueueAddPlayerEffect(player, 0x151e, 4, 0);
        data_ov020_0228204c.unk9f8++;
        return 0;
    case 6:
        if (Ov020_RunBattleStep(player) != 0) {
            data_ov020_0228204c.unk9f8++;
        }
        return 0;
    case 7:
        if (data_ov020_0228204c.unk9bc != 3) {
            Ov020_QueueCommand((data_ov020_0228204c.unk9bc + 0xb) | (player != 0 ? 0x8000 : 0), 0, 0, 0);
        }
        data_ov020_0228204c.unk9f8++;
        return 0;
    }
    return 1;
}
