#include "game/ov020_chain_state.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 6;
    u32 unk300_6 : 1;
    u32 unk300_7 : 25;
} Unk_0227ff30;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 unk0_15 : 1;
    u32 unk0_16 : 16;
} SummonEvent;

extern Unk_0227ff30 data_ov020_0227ff30;

extern int func_ov020_0223daf8(void);
extern int func_ov020_0224351c(void);
extern int func_ov020_02242d54(void);
extern int func_ov020_02242520(void);
extern int func_ov020_02242194(void);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Card_HasSameName(int first, int second);
extern int func_ov020_021c49e8(int player, int slot);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void func_ov020_02220e5c(int event, u32 details);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);

int func_ov020_02241628(void) {
    Ov020Summon *summon = &data_ov020_0227f840;
    SummonEvent event;
    int kind;
    int unkC;
    int id;

    if (data_ov020_0227f840.unk12_0) {
        if (func_ov020_0223daf8()) {
            data_ov020_0227f840.unk12_0 = 0;
        }
        return 1;
    }
    if (data_ov020_0227f840.unk12_4) {
        if (data_ov020_0227f840.unk12_5 && summon->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
            if (!data_ov020_0227ff30.unk300_6) {
                return 1;
            }
        } else {
            switch (data_ov020_0227f840.unk12_6) {
            case 1:
                if (!func_ov020_0224351c()) {
                    return 1;
                }
                break;
            case 2:
                if (!func_ov020_02242d54()) {
                    return 1;
                }
                break;
            case 3:
                if (!func_ov020_02242520()) {
                    return 1;
                }
                break;
            case 4:
                if (!func_ov020_02242194()) {
                    return 1;
                }
                break;
            }
            if (Ov020_GetSlot(summon->player, summon->slot)->card.id != 0) {
                id = Ov020_GetSlot(summon->player, summon->slot)->card.id;
                unkC = Ov020_GetSlot(summon->player, summon->slot)->faceUp;
                /* The result of this call is not used. */
                Ov020_GetSlot(summon->player, summon->slot);
                event.player = summon->player;
                event.slot = summon->slot;
                event.position = summon->position;
                event.faceUp = summon->faceUp;
                event.copy = Ov020_GetSlot(summon->player, summon->slot)->card.player
                    + Ov020_GetSlot(summon->player, summon->slot)->card.index * 2;
                event.unk0_15 = 0;
                if ((summon->unk4 & 1) && (summon->card == 0x1578 || summon->card == 0x166a)) {
                    event.unk0_15 = 1;
                }
                switch (data_ov020_0227f840.unk12_6) {
                case 1:
                    if (summon->faceUp) {
                        kind = 6;
                    } else {
                        kind = 9;
                    }
                    break;
                case 2:
                    if (Card_IsToon(id) && Card_IsSpecialSummonOnly(id)) {
                        kind = 8;
                    } else {
                        kind = 7;
                    }
                    break;
                default:
                    kind = 8;
                    break;
                }
                if (data_ov020_0227f840.unk4 & 0x20) {
                    int player = Ov020_GetSlot(summon->player, summon->slot)->card.player;
                    int slot;

                    for (slot = 5; slot < 10; slot++) {
                        if (Ov020_GetSlot(player, slot)->card.id == 0x1403) {
                            if (gOv020_Chain.eventDepth != 0) {
                                Ov020_QueueSetSlotCounter(player, slot, event.copy);
                            } else {
                                func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                        ((kind << 25) & 0x7e000000) | 0x200000 |
                                        (((u32)slot << 16) & 0x1f0000) |
                                        (Ov020_GetSlot(player, slot)->card.id & 0xffff),
                                    (u16)(Ov020_GetSlot(player, slot)->card.player +
                                          Ov020_GetSlot(player, slot)->card.index * 2),
                                    *(u32 *)&event);
                            }
                        }
                    }
                }
                if (unkC != 0) {
                    if (!Ov020_IsUnaffectedBySpell(summon->player, summon->slot, 0) &&
                        Ov020_GetSlot(summon->player, summon->slot)->battlePosition == 0) {
                        int i;

                        for (i = 0; i < 2; i++) {
                            int player = data_ov020_0228204c.turnPlayer ^ i;
                            int slot;

                            for (slot = 5; slot < 10; slot++) {
                                if (Ov020_IsCardActiveAt(player, slot, 0x16d0)) {
                                    func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                            ((kind << 25) & 0x7e000000) | 0x200000 |
                                            (((u32)slot << 16) & 0x1f0000) | 0x16d0,
                                        (u16)(Ov020_GetSlot(player, slot)->card.player +
                                              Ov020_GetSlot(player, slot)->card.index * 2),
                                        *(u32 *)&event);
                                }
                            }
                        }
                    }
                    if (kind == 6 || kind == 8) {
                        int i;

                        for (i = 0; i < 2; i++) {
                            int player = data_ov020_0228204c.turnPlayer ^ i;

                            if (Ov020_IsCardActiveAt(player, 10, 0x183f) &&
                                (Card_HasSameName(summon->card, 0xfe4) ||
                                 Card_HasSameName(summon->card, 0xfe5))) {
                                func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                        ((kind << 25) & 0x7e000000) |
                                        (((player != summon->player) << 24) & 0x1000000) | 0x2a183f,
                                    (u16)(Ov020_GetSlot(player, 10)->card.player +
                                          Ov020_GetSlot(player, 10)->card.index * 2),
                                    *(u32 *)&event);
                            }
                        }
                    }
                    if (func_ov020_021c49e8(summon->player, summon->slot)) {
                        switch (id) {
                        case 0x1298:
                        case 0x12bb:
                        case 0x14b4:
                        case 0x157b:
                        case 0x1586:
                        case 0x163f:
                            func_ov020_021e04ec(((summon->player << 31) & 0x80000000) |
                                    ((kind << 25) & 0x7e000000) | 0x200000 |
                                    ((summon->slot << 16) & 0x1f0000) |
                                    (summon->card & 0xffff),
                                event.copy, *(u32 *)&event);
                            break;
                        }
                    }
                    if (~((Ov020_GetSlot(summon->player, summon->slot)->flags >> 1) & 1) &
                        (Ov020_GetSlot(summon->player, summon->slot)->faceUp &
                         ~((Ov020_GetSlot(summon->player, summon->slot)->flags >> 5) & 1))) {
                        switch (id) {
                        case 0x127d:
                        case 0x127e:
                        case 0x127f:
                        case 0x12a5:
                        case 0x1563:
                        case 0x1564:
                        case 0x1565:
                        case 0x1566:
                            Ov020_QueueSetSlotFlag(summon->player, summon->slot, 0x17, 1);
                            break;
                        }
                    }
                    if (kind != 7) {
                        int slot;
                        int i;

                        for (i = 0; i < 2; i++) {
                            int player =data_ov020_0228204c.turnPlayer ^ i;

                            for (slot = 0; slot <= 4; slot++) {
                                if (Ov020_IsCardActiveAt(player, slot, 0x1398)) {
                                    func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                            ((kind << 25) & 0x7e000000) | 0x200000 |
                                            (((u32)slot << 16) & 0x1f0000) | 0x1398,
                                        (u16)(Ov020_GetSlot(player, slot)->card.player +
                                              Ov020_GetSlot(player, slot)->card.index * 2),
                                        *(u32 *)&event);
                                }
                            }
                        }
                    }
                    if (kind != 8) {
                        int slot;

                        for (slot = 0; slot <= 4; slot++) {
                            if (Ov020_IsCardActiveAt(1 - summon->player, slot, 0x1387)) {
                                func_ov020_021e04ec((((1 - summon->player) << 31) & 0x80000000) |
                                        ((kind << 25) & 0x7e000000) | 0x200000 |
                                        (((u32)slot << 16) & 0x1f0000) | 0x1387,
                                    (u16)(Ov020_GetSlot(1 - summon->player, slot)->card.player +
                                          Ov020_GetSlot(1 - summon->player, slot)->card.index * 2),
                                    *(u32 *)&event);
                            }
                        }
                    }
                }
                func_ov020_02220e5c((u16)kind, *(u32 *)&event);
            }
            if (data_ov020_0227f840.unk12_5 && summon->player == gOv020_DuelInfo.localPlayer) {
                Ov020_SendShortLinkMessage(0x16, 0, 0, 0);
            }
        }
        data_ov020_0227f840.unk12_4 = 0;
    }
    return data_ov020_0227f840.unk12_4;
}
