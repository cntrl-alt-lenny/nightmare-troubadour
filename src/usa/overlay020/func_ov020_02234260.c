#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_card_tables.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern CardPlayerAction *data_ov020_0227a338[];
extern CardPlayerAction *data_ov020_0227a334[];
extern int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0221ecfc(int event, u32 details);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int func_ov020_02235130(int id);
extern int Ov020_CountActiveCards(int id);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
extern int func_ov020_021bac78(int player, int slot, int sourceId, int sourcePlayer);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int Ov020_AiCompareBoards(int player);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern int Ov020_IsTargetPicked(void);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void func_ov020_02229104(int player, int slot, int skip);
extern void func_ov020_02227350(int player, int slot, int skip);
extern void func_ov020_02228f0c(int standbyPlayer, int skip);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern int func_ov020_021bb9f0(int player, int slot);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern int func_ov020_022350b8(int player, int area, int index);

int func_ov020_02234260(void) {
    int player = data_ov020_0227fc6c.turnPlayer;
    int flag = (Ov020_GetSlot(player, 0xb)->flags >> 0x17) & 1;
    int skip = flag != 0 || Ov020_SlotHasCurrentTurnEffect(player, 0xb, 0x137e) != 0;

    switch (data_ov020_0227fc6c.stepState) {
    case 0:
        if (skip != 0) {
            if (flag == 0) {
                Ov020_ShowPrompt(player, 0x134);
            }
            data_ov020_0227fc6c.stepState = 0xc8;
            return 0;
        }
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xc, 0, 0, 0);
        data_ov020_0227fc6c.stepState++;
        data_ov020_0227fc6c.phaseSubstep = 0;
        data_ov020_0227fc6c.scanIndex = 0;
        return 0;
    case 1: {
        u32 i;

        for (; data_ov020_0227fc6c.phaseSubstep < 0x2a; data_ov020_0227fc6c.phaseSubstep++) {
            if (data_ov020_0227a338[data_ov020_0227fc6c.phaseSubstep](player) == 0) {
                return 0;
            }
            data_ov020_0227fc6c.scanIndex = 0;
        }
        for (i = 0; i < 1; i++) {
            if (data_ov020_0227a334[i](player) == 0) {
                return 0;
            }
            data_ov020_0227fc6c.scanIndex = 0;
        }
        data_ov020_0227fc6c.stepState++;
        return 0;
    }
    case 2:
        func_ov020_0221ecfc(2, 0);
        data_ov020_0227fc6c.stepState++;
        return 0;
    case 3: {
        u32 i;

        for (i = 0; i < 1; i++) {
            if (data_ov020_0227a334[i](player) == 0) {
                return 0;
            }
            data_ov020_0227fc6c.scanIndex = 0;
        }
        data_ov020_0227fc6c.stepState = 0x64;
        return 0;
    }
    case 0x64:
        data_ov020_0227fc6c.scanIndex = 0;
        data_ov020_0227fc6c.stepState++;
        /* fall through */
    case 0x65:
        for (; data_ov020_0227fc6c.scanIndex < 10; data_ov020_0227fc6c.scanIndex++) {
            int slot = data_ov020_0227fc6c.scanIndex;

            if (Ov020_GetSlot(player, slot)->card.id != 0 && Ov020_GetSlot(player, slot)->faceUp != 0) {
                int id = Ov020_GetSlot(player, slot)->card.id;
                int failed = 0;

                switch (id) {
                case 0x1358:
                case 0x144a:
                    func_ov020_021dbb4c(player, id, data_ov020_0227fc6c.scanIndex);
                    if (Ov020_CountTributableMonstersExcept(player, (u16)((player & 0xff) | ((slot & 0xff) << 8))) > 0) {
                        data_ov020_0227fc6c.stepState = 0x78;
                        return 0;
                    }
                    failed = 1;
                    break;
                case 0x134a:
                case 0x1360:
                case 0x1381:
                case 0x13f4:
                case 0x13f9:
                case 0x1639:
                    func_ov020_021dbb4c(player, id, data_ov020_0227fc6c.scanIndex);
                    if (gOv020_Duel.players[player & 1].lifePoints <= func_ov020_02235130(id)) {
                        failed = 1;
                        break;
                    }
                    data_ov020_0227fc6c.stepState = 0x6e;
                    return 0;
                case 0x168c:
                case 0x168d:
                case 0x168e:
                case 0x168f:
                case 0x1690:
                case 0x1691:
                case 0x1692:
                    if (Ov020_CountActiveCards(0x169f) == 0) {
                        func_ov020_021dbb4c(player, id, data_ov020_0227fc6c.scanIndex);
                        if (gOv020_Duel.players[player & 1].lifePoints <= func_ov020_02235130(id)) {
                            failed = 1;
                        } else {
                            int cost = func_ov020_02235130(id);

                            Ov020_QueueLoseLifePointsAsCost(player, cost);
                            if (func_ov020_021bac78(player, data_ov020_0227fc6c.scanIndex, 0x16a2, player) != 0 &&
                                gOv020_Duel.players[(1 - player) & 1].lifePoints > cost) {
                                Ov020_QueueLoseLifePointsAsCost(1 - player, cost);
                            }
                            if (func_ov020_021bac78(player, data_ov020_0227fc6c.scanIndex, 0x16a2, 1 - player) != 0 &&
                                gOv020_Duel.players[player & 1].lifePoints > cost * 2) {
                                Ov020_QueueLoseLifePointsAsCost(player, cost);
                            }
                        }
                    }
                    break;
                }
                if (failed != 0) {
                    Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                }
            }
        }
        data_ov020_0227fc6c.stepState = 0x96;
        return 0;
    case 0x6e: {
        int id = Ov020_GetSlot(player, data_ov020_0227fc6c.scanIndex)->card.id;

        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0227fc6c.dialogResult = 1;
            switch (id) {
            case 0x1381:
                data_ov020_0227fc6c.dialogResult = gOv020_Duel.players[player & 1].lifePoints > 0x1770;
                break;
            case 0x1360:
                data_ov020_0227fc6c.dialogResult = Ov020_AiCompareBoards(player) <= 0;
                break;
            case 0x1639:
                data_ov020_0227fc6c.dialogResult = Ov020_AiCompareBoards(player) < 0;
                break;
            }
            if ((~((Ov020_GetSlot(player, data_ov020_0227fc6c.scanIndex)->flags >> 1) & 1) &
                 (Ov020_GetSlot(player, data_ov020_0227fc6c.scanIndex)->faceUp &
                  ~((Ov020_GetSlot(player, data_ov020_0227fc6c.scanIndex)->flags >> 5) & 1))) == 0) {
                data_ov020_0227fc6c.dialogResult = 0;
            }
        } else {
            char text[0x100];
            char format[0x80];

            Ov020_FormatText(format, 0xe8, Card_GetName(id));
            Ov020_FormatDialogNumber(text, format, func_ov020_02235130(id));
            Ov020_AskYesNo(Ov020_TextMessage(text));
        }
        data_ov020_0227fc6c.stepState++;
        return 0;
    }
    case 0x6f:
        if (data_ov020_0227fc6c.dialogResult != 0) {
            Ov020_QueueLoseLifePointsAsCost(
                player, func_ov020_02235130(Ov020_GetSlot(player, data_ov020_0227fc6c.scanIndex)->card.id));
        } else {
            Ov020_DestroySlotBySourceId(player, data_ov020_0227fc6c.scanIndex, 0, 0);
        }
        data_ov020_0227fc6c.scanIndex++;
        data_ov020_0227fc6c.stepState = 0x65;
        return 0;
    case 0x78: {
        char text[0x100];

        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0227fc6c.dialogResult = 0;
            data_ov020_0227fc6c.stepState++;
            return 0;
        }
        Ov020_FormatText(text, 0xe9, Card_GetName(Ov020_GetSlot(player, data_ov020_0227fc6c.scanIndex)->card.id));
        Ov020_AskYesNo(Ov020_TextMessage(text));
        data_ov020_0227fc6c.stepState++;
        return 0;
    }
    case 0x79:
        if (data_ov020_0227fc6c.dialogResult != 0) {
            data_ov020_0227fc6c.stepState++;
            func_ov020_0222a444(func_ov020_022350b8);
            return 0;
        }
        Ov020_DestroySlotBySourceId(player, data_ov020_0227fc6c.scanIndex, 0, 0);
        data_ov020_0227fc6c.scanIndex++;
        data_ov020_0227fc6c.stepState = 0x65;
        return 0;
    case 0x7a:
        if (Ov020_IsTargetPicked() == 0) {
            data_ov020_0227fc6c.stepState = 0x78;
            return 0;
        }
        Ov020_TributeOwnSlot(data_ov020_0227fc6c.selectedPlayer, data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
        data_ov020_0227fc6c.scanIndex++;
        data_ov020_0227fc6c.stepState = 0x65;
        return 0;
    case 0x96:
        data_ov020_0227fc6c.stepState = 0xc8;
        return 0;
    case 0xc8: {
        int i;

        for (i = 0; i < 5; i++) {
            if (Ov020_GetSlot(player, i)->card.id != 0 && Ov020_GetSlot(player, i)->faceUp != 0) {
                switch (Ov020_GetSlot(player, i)->card.id) {
                case 0xff9:
                    func_ov020_02229104(player, i, skip);
                    break;
                case 0x14ac:
                    func_ov020_02227350(player, i, skip);
                    break;
                }
            }
        }
        func_ov020_02228f0c(player, skip);
        for (i = 5; i < 10; i++) {
            if (Ov020_GetSlot(player, i)->card.id != 0 && Ov020_GetSlot(player, i)->faceUp != 0) {
                switch (Ov020_GetSlot(player, i)->card.id) {
                case 0x130d:
                case 0x131a:
                    Ov020_QueueIncrementOrResetSlotCounter(player, i, 1);
                    break;
                case 0x159c:
                    Ov020_QueueIncrementOrResetSlotCounter(player, i, 1);
                    if (skip == 0 && ((Ov020_GetSlot(player, i)->flags >> 5) & 1) == 0 &&
                        func_ov020_021bb9f0(player, i) + 1 == 2) {
                        int copy = Ov020_GetSlotEffectValue(player, i, 0x159c);
                        Ov020CardWord *word = Ov020_GetCardWordByCopy(copy);
                        int owner = word->player;

                        func_ov020_021dbb4c(player, 0x159c, i);
                        Ov020_DestroySlotBySourceId(player, i, 0, 0);
                        Ov020_QueueCommand(0x3e, (owner & 1) | 0x1e | ((copy & 0xff) << 6),
                                           (player & 1) | 0x16 | ((gOv020_Duel.players[player & 1].handCount & 0xff) << 6),
                                           0);
                    }
                    break;
                case 0x15a0:
                    Ov020_QueueIncrementOrResetSlotCounter(player, i, 1);
                    if (skip == 0) {
                        int turns = func_ov020_021bb9f0(player, i);

                        func_ov020_021dbb4c(player, Ov020_GetSlot(player, i)->card.id, i);
                        Ov020_QueueLoseLifePointsByEffect(player, 200 << turns, 0, 0x15a0);
                        Ov020_QueueLoseLifePointsByEffect(1 - player, 200 << turns, 1, 0x15a0);
                    }
                    break;
                case 0x15ee:
                    Ov020_QueueIncrementOrResetSlotCounter(player, i, 1);
                    break;
                case 0x187c:
                    Ov020_QueueIncrementOrResetSlotCounter(player, i, 1);
                    if (skip == 0 && ((Ov020_GetSlot(player, i)->flags >> 5) & 1) == 0 &&
                        func_ov020_021bb9f0(player, i) + 1 == 2) {
                        func_ov020_021dbb4c(player, 0x187c, i);
                        Ov020_DestroySlotBySourceId(player, i, 0, 0);
                    }
                    break;
                }
            }
        }
        for (i = 5; i < 10; i++) {
            if (Ov020_GetSlot(1 - player, i)->card.id != 0 && Ov020_GetSlot(1 - player, i)->faceUp != 0) {
                switch (Ov020_GetSlot(1 - player, i)->card.id) {
                case 0x1286: {
                    int equipped = Ov020_GetEquippedSlot(1 - player, i);
                    int targetPlayer = equipped & 0xff;
                    int targetSlot = ((u16)equipped >> 8) & 0xff;

                    if (equipped != 0xffff && Ov020_GetSlotLinkKind(targetPlayer, targetSlot, 1 - player, i) == 10) {
                        Ov020_QueueSetSlotCounter(1 - player, i, 1);
                    }
                    break;
                }
                }
            }
        }
        data_ov020_0227fc6c.stepState++;
        return 0;
    }
    }
    return 1;
}
