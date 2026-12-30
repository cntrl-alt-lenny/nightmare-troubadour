#include "../game/ov020_events.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_022469c8(int player, int card, int faceUp, int count, u16 *list, int arg5);
extern void func_ov020_021b67cc(int text, int low, int high);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void Ov020_QueueShowCardEffect(int player, u16 cardId);
extern int func_ov020_021bc73c(int player, int slot, int mode);
extern int func_ov020_021bc648(int player, int slot);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern int func_ov020_02242088(int event);
extern int func_ov020_021ec388(void);
extern void func_ov020_02228e14(int summonPlayer, int summonSlot);
extern int func_ov020_021c292c(int player, int slot);
extern void func_ov020_021d3d34(int a, int b, int c, int d, int unused);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_022413bc(void) {
    Ov020Summon *summon = &data_ov020_0227d460;
    /* Only the low half is set. Reading through a union changes the event stores. */
    Ov020SummonEvent payload;
    int tributes[3];
    int count;
    int attack;
    int defense;
    int i;
    int card;

    switch (summon->phase) {
    case 0:
        if (summon->position == 2) {
            if (gOv020_PlayerTypes[summon->player] == 1) {
                data_ov020_0227fc6c.dialogResult = func_ov020_022469c8(summon->player,
                        summon->card, summon->faceUp,
                        summon->count, summon->unkC, 0);
            } else {
                func_ov020_021b67cc(0xf7, summon->card, summon->faceUp);
            }
        }
        data_ov020_0227d460.phase++;
        return 0;
    case 1:
        if (summon->position == 2) {
            summon->position = data_ov020_0227fc6c.dialogResult;
            if (summon->position == 0) {
                summon->faceUp = 1;
            }
        }
        if (summon->faceUp) {
            Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x5e,
                    summon->card, 0, summon->count);
        }
        for (i = 0; i < summon->count; i++) {
            Ov020_QueueCommand(((u8)summon->unkC[i] ? 0x8000 : 0) | 0x48,
                    (u8)(summon->unkC[i] >> 8), 0, 0);
        }
        for (i = 0; i < summon->count; i++) {
            Ov020_TributeOwnSlot((u8)summon->unkC[i], (u8)(summon->unkC[i] >> 8));
            if (i > 0 && summon->unkC[i] == summon->unkC[i - 1]) {
                Ov020_QueueShowCardEffect(summon->player,
                        Ov020_GetSlot((u8)summon->unkC[i],
                                (u8)(summon->unkC[i] >> 8))->card.id);
            }
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x4d,
                summon->card,
                summon->copy | ((summon->slot & 0xff) << 8),
                (summon->faceUp & 0xff) | ((summon->position & 0xff) << 8));
        count = 0;
        for (i = 0; i < summon->count; i++) {
            if (i == 0 || summon->unkC[i] != summon->unkC[i - 1]) {
                tributes[count++] = summon->unkC[i];
            }
        }
        switch (summon->card) {
        case 0x1388:
            if (summon->faceUp && count == 3) {
                attack = 0;
                defense = 0;
                for (i = 0; i < count; i++) {
                    attack += func_ov020_021bc73c(tributes[i] & 0xff,
                            ((u16)tributes[i] >> 8) & 0xff, 1);
                    defense += func_ov020_021bc648(tributes[i] & 0xff,
                            ((u16)tributes[i] >> 8) & 0xff);
                }
                Ov020_QueueSetSlotCounter(summon->player, summon->slot, attack / 10);
                Ov020_QueueAddSlotEffect(summon->player, summon->slot, 0x1388, 3,
                        defense / 10);
            }
            break;
        case 0x1654:
            if (summon->faceUp && count == 2) {
                attack = func_ov020_021bc73c(tributes[0] & 0xff,
                        ((u16)tributes[0] >> 8) & 0xff, 1) +
                    func_ov020_021bc73c(tributes[1] & 0xff,
                        ((u16)tributes[1] >> 8) & 0xff, 1);
                Ov020_QueueSetSlotCounter(summon->player, summon->slot, attack);
            }
            break;
        case 0x1688:
            if (summon->faceUp && count == 1) {
                Ov020_QueueSetSlotCounter(summon->player, summon->slot,
                        func_ov020_021bc73c(tributes[0] & 0xff,
                                ((u16)tributes[0] >> 8) & 0xff, 1) * 2);
            }
            break;
        }
        data_ov020_0227d460.phase++;
        return 0;
    case 2:
        if (!summon->faceUp) {
            summon->phase = 9;
            return 0;
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x2b,
                summon->card, summon->slot, 0);
        data_ov020_0227d460.phase = 3;
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return func_ov020_02242088(0x1f);
    case 8:
        if (Ov020_GetSlot(summon->player, summon->slot)->card.id == 0) {
            return 1;
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x43,
                summon->slot, data_ov020_0227d460.unk4, summon->count);
        data_ov020_0227d460.phase++;
        return 0;
    case 9:
        if (func_ov020_021ec388()) {
            return 0;
        }
        for (i = 0; i < summon->count; i++) {
            card = Ov020_GetCopyCardId(summon->unk9[i]);
            if (card == 0x14f3) {
                func_ov020_021de420((((unsigned int)summon->player << 31) & 0x80000000) | 0x500000 |
                            (card & 0xffff),
                        summon->unk9[i], 0);
            }
        }
        if (summon->count >= 2) {
            for (i = 5; i < 10; i++) {
                if (Ov020_IsCardActiveAt(summon->player, i, 0x1662)) {
                    func_ov020_021de420((((unsigned int)summon->player << 31) & 0x80000000) | 0x200000 |
                                (((u32)i << 16) & 0x1f0000) | 0x1662,
                            (u16)(Ov020_GetSlot(summon->player, i)->card.player
                                + Ov020_GetSlot(summon->player, i)->card.index * 2), 0);
                }
            }
        }
        if (summon->faceUp) {
            func_ov020_02228e14(summon->player, summon->slot);
            if (func_ov020_021c292c(summon->player, summon->slot)) {
                payload.player = summon->player;
                payload.slot = summon->slot;
                payload.faceUp = 1;
                payload.position = summon->position;
                payload.copy = Ov020_GetSlot(summon->player, summon->slot)->card.index * 2
                    + Ov020_GetSlot(summon->player, summon->slot)->card.player;
                payload.bit15 = 0;
                switch (summon->card) {
                case 0x13b5:
                case 0x154b:
                    if (summon->count < 3) {
                        break;
                    }
                    /* fall through */
                case 0x174d:
                    if (summon->count == 0) {
                        break;
                    }
                    /* fall through */
                case 0x119a:
                case 0x120e:
                case 0x128a:
                case 0x128e:
                case 0x1293:
                case 0x1334:
                case 0x1341:
                case 0x14ac:
                case 0x14c6:
                case 0x14cc:
                case 0x1503:
                case 0x1526:
                case 0x1617:
                case 0x1694:
                case 0x16f8:
                case 0x170c:
                case 0x17ee:
                case 0x1807:
                case 0x180b:
                case 0x180c:
                    func_ov020_021de420((((unsigned int)summon->player << 31) & 0x80000000) | 0xc200000 |
                                ((summon->slot << 16) & 0x1f0000) |
                                (summon->card & 0xffff),
                            payload.copy, *(u32 *)&payload);
                    break;
                }
            }
            if (~((Ov020_GetSlot(summon->player, summon->slot)->flags >> 1) & 1) &
                (Ov020_GetSlot(summon->player, summon->slot)->faceUp &
                 ~((Ov020_GetSlot(summon->player, summon->slot)->flags >> 5) & 1))) {
                switch (summon->card) {
                case 0x12b4:
                    if (summon->position == 0) {
                        func_ov020_021d3d34(summon->player, summon->slot, 0, 0, 0);
                    }
                    break;
                case 0x133d:
                case 0x13e8:
                    func_ov020_021dbb4c(summon->player, summon->card, summon->slot);
                    Ov020_DestroySlotBySourceId(summon->player, summon->slot, 0, 0);
                    break;
                }
            }
        }
        data_ov020_0227d460.phase++;
        return 0;
    }
    return 1;
}
