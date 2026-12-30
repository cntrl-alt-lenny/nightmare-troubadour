#include "../game/ov020_slot_effects.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern int func_ov020_02233d30(int player);
extern int func_ov020_02233cc8(int player);
extern int func_ov020_021c018c(int player, int slot, int mode);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern int Ov020_RunBattleStep(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_022339e4(void) {
    int player = data_ov020_0227fc6c.turnPlayer;
    int defenderSlot;
    int attackerSlot;
    int other;

    switch (data_ov020_0227fc6c.unk9f8) {
    case 0:
        data_ov020_0227fc6c.unk9bc = data_ov020_0227fc6c.phase;
        data_ov020_0227fc6c.unk9f8++;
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
        data_ov020_0227fc6c.unk9f8++;
        return 0;
    case 2:
        Ov020_OpenCardList(player, 6, 0x151e, 0);
        data_ov020_0227fc6c.unk9f8++;
        return 0;
    case 3:
        func_ov020_0223efb8(player, Ov020_GetChosenListCard(), 1, 0, 0x151e << 16);
        data_ov020_0227fc6c.unk9f8++;
        return 0;
    case 4:
        attackerSlot = func_ov020_02233d30(player);
        other = 1 - player;
        defenderSlot = func_ov020_02233cc8(other);
        if (attackerSlot >= 0 && defenderSlot >= 0 && func_ov020_021c018c(player, attackerSlot, 1) != 0 &&
            Ov020_CanAttackMonster(player, attackerSlot, other, defenderSlot, 1) != 0) {
            data_ov020_0227fc6c.unk9f8++;
            return 0;
        }
        return 1;
    case 5:
        if (data_ov020_0227fc6c.unk9bc == 3) {
            data_ov020_0227fc6c.battleStep = 1;
            data_ov020_0227fc6c.battleStepState = 0;
        }
        Ov020_QueueAddPlayerEffect(player, 0x151e, 4, 0);
        data_ov020_0227fc6c.unk9f8++;
        return 0;
    case 6:
        if (Ov020_RunBattleStep(player) != 0) {
            data_ov020_0227fc6c.unk9f8++;
        }
        return 0;
    case 7:
        if (data_ov020_0227fc6c.unk9bc != 3) {
            Ov020_QueueCommand((data_ov020_0227fc6c.unk9bc + 0xb) | (player != 0 ? 0x8000 : 0), 0, 0, 0);
        }
        data_ov020_0227fc6c.unk9f8++;
        return 0;
    }
    return 1;
}
