#include "../game/ov020_prompt.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

typedef int (*PhaseStep)(int player);
extern PhaseStep data_ov020_0227a04c[];
extern PhaseStep data_ov020_0227a008[];
extern PhaseStep data_ov020_02279ff4[];
extern int Ov020_CheckLastTurnLoneSide(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0221ea74(int event, u32 details);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern void func_ov020_021db984(int player, u16 a, int b);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021bb8ac(int player, int slot);
extern int func_ov020_021bb840(int player, int slot);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021bde74(int player, int slot, int cardId, int sourceSlot, int check);
extern int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_RemoveOwnSlotFromPlay(int player, int slot, int flags);

int func_ov020_0223139c(void) {
    char text[0x100];
    int i;
    int j;
    int player = data_ov020_0227f9cc.turnPlayer;
    int skip = (Ov020_GetSlot(player, 0xb)->flags >> 23) & 1;

    if (data_ov020_0227f9cc.stepState != 0 && Ov020_CheckLastTurnLoneSide(player) == 0) {
        return 0;
    }

    switch (data_ov020_0227f9cc.stepState) {
    case 0:
        if (skip == 0) {
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x10, 0, 0, 0);
        }
        data_ov020_0227f9cc.stepState++;
        data_ov020_0227f9cc.phaseSubstep = 0;
        data_ov020_0227f9cc.scanIndex = 0;
        return 0;

    case 1:
        if (skip == 0) {
            func_ov020_0221ea74(5, 0);
        }
        data_ov020_0227f9cc.stepState++;
        return 0;

    case 2:
        data_ov020_0227f9cc.stepState++;
        data_ov020_0227f9cc.phaseSubstep = 0;
        data_ov020_0227f9cc.scanIndex = 5;
        /* fall through */
    case 3:
        for (; data_ov020_0227f9cc.scanIndex < 10; data_ov020_0227f9cc.scanIndex++) {
            int slot = data_ov020_0227f9cc.scanIndex;
            int cardId = Ov020_GetSlot(player, slot)->card.id;

            if (cardId != 0 && Ov020_GetSlot(player, slot)->faceUp != 0) {
                switch (cardId) {
                case 0xfee:
                    if (((Ov020_GetSlot(player, slot)->flags >> 5) & 1) == 0) {
                        Ov020_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        data_ov020_0227f9cc.scanIndex++;
                        return 0;
                    }
                    break;
                case 0x150e:
                    switch (data_ov020_0227f9cc.phaseSubstep) {
                    case 0:
                        func_ov020_021db984(player, cardId, data_ov020_0227f9cc.scanIndex);
                        data_ov020_0227f9cc.phaseSubstep++;
                        break;
                    case 1:
                        if (gOv020_HandCounts[player & 1].value != 0) {
                            if (gOv020_PlayerTypes[player] == 1) {
                                data_ov020_0227f9cc.dialogResult = 1;
                            } else {
                                Ov020_FormatText(text, 0xee, Card_GetName(cardId));
                                Ov020_AskYesNo(Ov020_TextMessage(text));
                            }
                        } else {
                            data_ov020_0227f9cc.dialogResult = 0;
                        }
                        data_ov020_0227f9cc.phaseSubstep++;
                        break;
                    case 2:
                        if (data_ov020_0227f9cc.dialogResult != 0) {
                            Ov020_RequestDiscard(player, 1, 0, 0);
                        } else {
                            Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                        }
                        data_ov020_0227f9cc.phaseSubstep = 0;
                        data_ov020_0227f9cc.scanIndex++;
                        break;
                    }
                    return 0;
                }
            }
        }
        data_ov020_0227f9cc.stepState++;
        data_ov020_0227f9cc.scanIndex = 5;
        /* fall through */
    case 4:
        for (; data_ov020_0227f9cc.scanIndex < 10; data_ov020_0227f9cc.scanIndex++) {
            int slot = data_ov020_0227f9cc.scanIndex;

            if (Ov020_GetSlot(1 - player, slot)->card.id != 0 && Ov020_GetSlot(1 - player, slot)->faceUp != 0) {
                switch (Ov020_GetSlot(1 - player, slot)->card.id) {
                case 0x1102:
                    Ov020_QueueIncrementOrResetSlotCounter(1 - player, slot, 1);
                    if (skip == 0 && func_ov020_021bb8ac(1 - player, slot) + 1 == 3) {
                        Ov020_DestroySlotBySourceId(1 - player, slot, 0, 0);
                    }
                    data_ov020_0227f9cc.scanIndex++;
                    return 0;
                case 0x1400:
                    Ov020_QueueIncrementOrResetSlotCounter(1 - player, slot, 1);
                    if (skip == 0 && func_ov020_021bb8ac(1 - player, slot) + 1 == 2) {
                        Ov020_DestroySlotBySourceId(1 - player, slot, 0, 0);
                    }
                    data_ov020_0227f9cc.scanIndex++;
                    return 0;
                }
            }
        }
        data_ov020_0227f9cc.stepState++;
        return 0;

    case 5: {
        for (i = 0; i < 2; i++) {
            int owner = player ^ i;
            int slot;

            for (slot = 5; slot < 10; slot++) {
                if (Ov020_GetSlot(owner, slot)->card.id == 0x149d && Ov020_GetSlot(owner, slot)->faceUp != 0) {
                    int equipped = Ov020_GetEquippedSlot(owner, slot);
                    int targetPlayer = equipped & 0xff;
                    int targetSlot = (equipped >> 8) & 0xff;

                    if (targetPlayer == player) {
                        Ov020_QueueIncrementOrResetSlotCounter(owner, slot, 1);
                        if (skip == 0 && ((Ov020_GetSlot(owner, slot)->flags >> 5) & 1) == 0 &&
                            func_ov020_021bb8ac(owner, slot) == 1) {
                            int destroyed = 0;

                            func_ov020_021db984(owner, 0x149d, slot);
                            Ov020_GetSlot(owner, slot)->card.id = 0;
                            if (func_ov020_021bde74(targetPlayer, targetSlot, 0x149d, slot, 1) != 0) {
                                destroyed = Ov020_DestroySlotBySourceId(targetPlayer, targetSlot,
                                                                        owner != targetPlayer, 0x149d);
                            }
                            Ov020_GetSlot(owner, slot)->card.id = 0x149d;
                            if (destroyed != 0) {
                                Ov020_ReturnSlotToHandBySourceCardId(owner, slot, 0, 0);
                            }
                        }
                    }
                }
            }
        }
        data_ov020_0227f9cc.stepState++;
        return 0;
    }

    case 6: {
        for (j = 0; j < 2; j++) {
            int owner = player ^ j;
            int destroy;
            int remove;
            int opposing;
            int count;
            int slot;

            for (slot = 0;slot < 5; slot++) {
                u16 cardId = Ov020_GetSlot(owner, slot)->card.id;

                if (cardId != 0) {
                    destroy = 0;
                    remove = 0;
                    opposing = 0;
                    if (owner == player) {
                        count = func_ov020_021bb840(owner, slot);
                        if (count > 0) {
                            Ov020_QueueCommand((owner != 0 ? 0x8000 : 0) | 0x45, slot, count - 1, 0);
                            if (skip == 0 && count - 1 == 0) {
                                destroy = 1;
                                opposing = 1;
                            }
                        }
                    }
                    if (Ov020_SlotHasEffect(owner, slot, 0x1337) != 0) {
                        destroy = 1;
                    }
                    if (Ov020_SlotHasEffect(owner, slot, 0x1409) != 0) {
                        destroy = 1;
                    }
                    if (Ov020_SlotHasEffect(owner, slot, 0x1481) != 0) {
                        destroy = 1;
                    }
                    if (Ov020_SlotHasEffect(owner, slot, 0x16a4) != 0) {
                        destroy = 1;
                    }
                    if (Ov020_SlotHasEffect(owner, slot, 0x16ce) != 0) {
                        destroy = 1;
                    }
                    if (Ov020_SlotHasEffect(owner, slot, 0x17be) != 0) {
                        remove = 1;
                    }
                    if (destroy != 0) {
                        Ov020_DestroySlotBySourceId(owner, slot, opposing, 0);
                    } else if (remove != 0) {
                        Ov020_RemoveOwnSlotFromPlay(owner, slot, 0);
                    }
                }
            }
        }
        data_ov020_0227f9cc.stepState++;
        return 0;
    }

    case 7:
        if (skip != 0) {
            return 1;
        }
        data_ov020_0227f9cc.stepState = 10;
        /* fall through */
    case 10:
        data_ov020_0227f9cc.stepState++;
        data_ov020_0227f9cc.phaseSubstep = 0;
        data_ov020_0227f9cc.scanIndex = 0;
        /* fall through */
    case 11:
        while (data_ov020_0227f9cc.phaseSubstep < 0x15) {
            if (data_ov020_0227a04c[data_ov020_0227f9cc.phaseSubstep](player) == 0) {
                return 0;
            }
            data_ov020_0227f9cc.phaseSubstep++;
            data_ov020_0227f9cc.scanIndex = 0;
        }
        data_ov020_0227f9cc.stepState++;
        data_ov020_0227f9cc.phaseSubstep = 0;
        data_ov020_0227f9cc.scanIndex = 0;
        return 0;

    case 12: {
        u32 i;

        for (i = 0; i < 7; i++) {
            if (data_ov020_0227a008[i](player) == 0) {
                return 0;
            }
        }
        data_ov020_0227f9cc.stepState++;
        data_ov020_0227f9cc.phaseSubstep = 0;
        data_ov020_0227f9cc.scanIndex = 0;
        return 0;
    }

    case 13:
        while (data_ov020_0227f9cc.phaseSubstep < 5) {
            if (data_ov020_02279ff4[data_ov020_0227f9cc.phaseSubstep](player) == 0) {
                return 0;
            }
            data_ov020_0227f9cc.phaseSubstep++;
            data_ov020_0227f9cc.scanIndex = 0;
        }
        data_ov020_0227f9cc.stepState++;
        data_ov020_0227f9cc.phaseSubstep = 0;
        data_ov020_0227f9cc.scanIndex = 0;
        return 0;
    }
    return 1;
}
