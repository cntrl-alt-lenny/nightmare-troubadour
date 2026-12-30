#include "game/ov020_effect_steps.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_slot_effects.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 1;
    u32 unk0_16 : 16;
} SummonPayload;

extern int func_ov020_02248b28(int player, int card, int faceUp, int count, u16 *list, int arg5);
extern void func_ov020_021b886c(int text, int low, int high);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Card_IsToken(int id);
extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021c49e8(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02242520(void) {
    SummonPayload payload;
    int triggers;
    u16 found;
    Ov020Summon *summon = &data_ov020_0227f840;

    switch (summon->phase) {
    case 0:
        if (summon->position == 2) {
            if (gOv020_PlayerTypes[summon->player] == 1) {
                data_ov020_0228204c.dialogResult = func_ov020_02248b28(summon->player,
                        summon->card, summon->faceUp,
                        summon->count, summon->unkC, 1);
            } else {
                func_ov020_021b886c(0xf7, summon->card, summon->faceUp);
            }
        }
        data_ov020_0227f840.phase++;
        return 0;
    case 1:
        if (summon->position == 2) {
            summon->position = data_ov020_0228204c.dialogResult;
            if (summon->position == 0) {
                summon->faceUp = 1;
            }
        }
        if (summon->faceUp) {
            Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x5e,
                    summon->card, 0, 5);
        }
        data_ov020_0227f840.phase++;
        return 0;
    case 2:
        if (Card_IsToken(summon->card)) {
            Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x46,
                    (u16)((u8)(summon->faceUp | (summon->position << 1) |
                               (summon->slot << 4)) << 8),
                    summon->card, 0);
        } else {
            if (summon->card == 0x1578) {
                Ov020_QueueAddPlayerEffect(summon->player,
                        (u16)summon->card, 1, 0);
            }
            Ov020_QueueCommand(0x2c,
                    (summon->player & 0xff) | ((summon->slot & 0xff) << 8),
                    summon->copy,
                    (summon->faceUp & 0xff) | ((summon->position & 0xff) << 8));
            if (summon->unk4 & 1) {
                switch (summon->card) {
                case 0x13a6:
                    Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                            summon->card, 5, 0);
                    break;
                case 0x1472:
                case 0x1636:
                    found = Ov020_FindCard(summon->copy);
                    Ov020_QueueAddSlotEffect(summon->player, summon->slot, 0x1472, 5, found);
                    break;
                }
            }
        }
        data_ov020_0227f840.phase = 8;
        return 0;
    case 8:
        if (Ov020_GetSlot(summon->player, summon->slot)->card.id == 0) {
            return 1;
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x43,
                summon->slot, data_ov020_0227f840.unk4,summon->count);
        data_ov020_0227f840.phase++;
        return 0;
    case 9:
        switch (summon->unk6) {
        case 0x14a7:
        case 0x14f7:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 3, 0);
            break;
        case 0x151e:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 1, 1);
            break;
        case 0x15ed:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 1, 0);
            break;
        case 0x16a4:
        case 0x17be:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 2, 0);
            break;
        }
        if (func_ov020_021c49e8(summon->player, summon->slot)) {
            triggers = 0;
            switch (summon->card) {
            case 0x12b1:
            case 0x1388:
            case 0x14fc:
            case 0x167c:
            case 0x16f8:
            case 0x16fb:
            case 0x17ee:
            case 0x1807:
            case 0x180b:
            case 0x180c:
                triggers = 1;
                break;
            case 0x16f7:
                if (data_ov020_0227f840.unk4 & 0x20) {
                    triggers = 1;
                }
                break;
            case 0x185c:
                if (summon->unk6 == summon->card) {
                    triggers = 1;
                }
                break;
            }
            if (triggers) {
                payload.player = summon->player;
                payload.slot = summon->slot;
                payload.unk0_14 = 1;
                payload.position = summon->position;
                payload.copy = Ov020_GetSlot(summon->player, summon->slot)->card.index * 2
                    + Ov020_GetSlot(summon->player, summon->slot)->card.player;
                payload.unk0_15 = 0;
                func_ov020_021e04ec(((summon->player << 31) & 0x80000000) | 0x10200000 |
                            ((summon->slot << 16) & 0x1f0000) |
                            (summon->card & 0xffff),
                        payload.copy, *(u32 *)&payload);
            }
        }
        /* The results of these three calls are not used. */
        Ov020_GetSlot(summon->player, summon->slot);
        Ov020_GetSlot(summon->player, summon->slot);
        Ov020_GetSlot(summon->player, summon->slot);
        data_ov020_0227f840.phase++;
        return 0;
    }
    return 1;
}
