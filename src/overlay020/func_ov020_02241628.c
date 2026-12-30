typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9[9];
    u16 unk12_0 : 1;
    u16 unk12_1 : 3;
    u16 unk12_4 : 1;
    u16 unk12_5 : 1;
    u16 unk12_6 : 3;
    u16 unk12_9 : 7;
} Ov020Summon;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 6;
    u32 unk300_6 : 1;
    u32 unk300_7 : 25;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x4c0];
    int unk4c0;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 unk0_15 : 1;
    u32 unk0_16 : 16;
} SummonEvent;

extern Ov020Summon data_ov020_0227f840;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0227ff30 data_ov020_0227ff30;
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_0223daf8(void);
extern int func_ov020_0224351c(void);
extern int func_ov020_02242d54(void);
extern int func_ov020_02242520(void);
extern int func_ov020_02242194(void);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToon(int id);
extern int func_0202af8c(int card);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int func_ov020_021c0420(int a, int b, int c);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int Card_HasSameName(int first, int second);
extern int func_ov020_021c49e8(int player, int slot);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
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
            if (func_ov020_021ca8b8(summon->player, summon->slot)->id != 0) {
                id = func_ov020_021ca8b8(summon->player, summon->slot)->id;
                unkC = func_ov020_021ca8b8(summon->player, summon->slot)->unkC;
                /* The result of this call is not used. */
                func_ov020_021ca8b8(summon->player, summon->slot);
                event.player = summon->player;
                event.slot = summon->slot;
                event.position = summon->position;
                event.faceUp = summon->faceUp;
                event.copy = func_ov020_021ca8b8(summon->player, summon->slot)->copyLow
                    + func_ov020_021ca8b8(summon->player, summon->slot)->copyHigh * 2;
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
                    if (Card_IsToon(id) && func_0202af8c(id)) {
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
                    int player = func_ov020_021ca8b8(summon->player, summon->slot)->copyLow;
                    int slot;

                    for (slot = 5; slot < 10; slot++) {
                        if (func_ov020_021ca8b8(player, slot)->id == 0x1403) {
                            if (data_ov020_02280274.unk4c0 != 0) {
                                func_ov020_021d3e44(player, slot, event.copy);
                            } else {
                                func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                        ((kind << 25) & 0x7e000000) | 0x200000 |
                                        (((u32)slot << 16) & 0x1f0000) |
                                        (func_ov020_021ca8b8(player, slot)->id & 0xffff),
                                    (u16)(func_ov020_021ca8b8(player, slot)->copyLow +
                                          func_ov020_021ca8b8(player, slot)->copyHigh * 2),
                                    *(u32 *)&event);
                            }
                        }
                    }
                }
                if (unkC != 0) {
                    if (!func_ov020_021c0420(summon->player, summon->slot, 0) &&
                        func_ov020_021ca8b8(summon->player, summon->slot)->unk8 == 0) {
                        int i;

                        for (i = 0; i < 2; i++) {
                            int player = data_ov020_0228204c.turnPlayer ^ i;
                            int slot;

                            for (slot = 5; slot < 10; slot++) {
                                if (func_ov020_021c4a40(player, slot, 0x16d0)) {
                                    func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                            ((kind << 25) & 0x7e000000) | 0x200000 |
                                            (((u32)slot << 16) & 0x1f0000) | 0x16d0,
                                        (u16)(func_ov020_021ca8b8(player, slot)->copyLow +
                                              func_ov020_021ca8b8(player, slot)->copyHigh * 2),
                                        *(u32 *)&event);
                                }
                            }
                        }
                    }
                    if (kind == 6 || kind == 8) {
                        int i;

                        for (i = 0; i < 2; i++) {
                            int player = data_ov020_0228204c.turnPlayer ^ i;

                            if (func_ov020_021c4a40(player, 10, 0x183f) &&
                                (Card_HasSameName(summon->card, 0xfe4) ||
                                 Card_HasSameName(summon->card, 0xfe5))) {
                                func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                        ((kind << 25) & 0x7e000000) |
                                        (((player != summon->player) << 24) & 0x1000000) | 0x2a183f,
                                    (u16)(func_ov020_021ca8b8(player, 10)->copyLow +
                                          func_ov020_021ca8b8(player, 10)->copyHigh * 2),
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
                    if (~((func_ov020_021ca8b8(summon->player, summon->slot)->unk14 >> 1) & 1) &
                        (func_ov020_021ca8b8(summon->player, summon->slot)->unkC &
                         ~((func_ov020_021ca8b8(summon->player, summon->slot)->unk14 >> 5) & 1))) {
                        switch (id) {
                        case 0x127d:
                        case 0x127e:
                        case 0x127f:
                        case 0x12a5:
                        case 0x1563:
                        case 0x1564:
                        case 0x1565:
                        case 0x1566:
                            func_ov020_021da788(summon->player, summon->slot, 0x17, 1);
                            break;
                        }
                    }
                    if (kind != 7) {
                        int slot;
                        int i;

                        for (i = 0; i < 2; i++) {
                            int player =data_ov020_0228204c.turnPlayer ^ i;

                            for (slot = 0; slot <= 4; slot++) {
                                if (func_ov020_021c4a40(player, slot, 0x1398)) {
                                    func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                            ((kind << 25) & 0x7e000000) | 0x200000 |
                                            (((u32)slot << 16) & 0x1f0000) | 0x1398,
                                        (u16)(func_ov020_021ca8b8(player, slot)->copyLow +
                                              func_ov020_021ca8b8(player, slot)->copyHigh * 2),
                                        *(u32 *)&event);
                                }
                            }
                        }
                    }
                    if (kind != 8) {
                        int slot;

                        for (slot = 0; slot <= 4; slot++) {
                            if (func_ov020_021c4a40(1 - summon->player, slot, 0x1387)) {
                                func_ov020_021e04ec((((1 - summon->player) << 31) & 0x80000000) |
                                        ((kind << 25) & 0x7e000000) | 0x200000 |
                                        (((u32)slot << 16) & 0x1f0000) | 0x1387,
                                    (u16)(func_ov020_021ca8b8(1 - summon->player, slot)->copyLow +
                                          func_ov020_021ca8b8(1 - summon->player, slot)->copyHigh * 2),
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
