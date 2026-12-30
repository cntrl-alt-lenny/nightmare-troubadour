typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 1;
    u16 unk4_1 : 4;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 16;
    u32 unk300_16 : 1;
    u32 unk300_17 : 1;
    u32 unk300_18 : 1;
    u32 unk300_19 : 13;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[0x9c8 - 0x9b4];
    int unk9c8;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
    u16 unk82;
} Unk_02280674;

typedef struct {
    u16 player : 1;
    u16 slot : 5;
    u16 unk0_6 : 10;
    u8 pad2[0x16];
} UnkLinkLocation;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
    u8 pad488[4];
    int unk48c;
    int unk490;
    int unk494;
    int unk498;
    int unk49c;
    u8 pad4a0[0x4ac - 0x4a0];
    int unk4ac;
    int unk4b0;
    int unk4b4;
    u8 pad4b8[0x4c8 - 0x4b8];
    int unk4c8;
    int unk4cc;
    u8 pad4d0[0x570 - 0x4d0];
    int unk570;
    u8 pad574[0x57c - 0x574];
    int unk57c;
    int unk580;
    u8 pad584[0x590 - 0x584];
    int unk590;
} UnkState;

extern UnkState data_ov020_02280274;
extern Unk_02280674 data_ov020_02280674;
extern Ov020Effect data_ov020_02280574[];
extern Unk_0227ff30 data_ov020_0227ff30;
extern Unk_0228204c data_ov020_0228204c;
extern UnkLinkLocation data_ov020_02280576[];

extern int func_ov020_021ba614(void);
extern int func_ov020_0222ab60(void);
extern void func_ov020_02220d9c(int kind);
extern int func_ov020_021dff78(Ov020Effect *effect);
extern void func_ov020_021ddbbc(int player, int area, u16 cardId, int index);
extern u32 Card_GetType(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202a61c(int id);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int Ov020_HasStartEffectHandler(Ov020Effect *effect);
extern int func_ov020_021e0760(Ov020Effect *effect);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);
extern int func_ov020_0222b748(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_HasChooseEffectHandler(Ov020Effect *effect);
extern int func_ov020_0222b6bc(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);
extern void Ov020_QueueGainLifePoints(int side, int amount);
extern void func_ov020_021bab9c(Ov020Effect *effect);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_022285e0(void);
extern int func_ov020_021dfee0(Ov020Effect *effect);
extern int func_ov020_021df8fc(Ov020Effect *effect, int player);

int func_ov020_021dee48(void) {
    Ov020Effect *effect = &data_ov020_02280574[data_ov020_02280274.unk494];
    Ov020Effect *previous = data_ov020_02280274.unk494 > 0
            ? &data_ov020_02280574[data_ov020_02280274.unk494 - 1] : 0;
    Ov020Effect *last = &data_ov020_02280574[data_ov020_02280674.unk80 - 1];

    switch (data_ov020_02280274.unk490) {
    case 0:
        if (func_ov020_021ba614()) {
            return 1;
        }
        if (func_ov020_0222ab60()) {
            return 1;
        }
        data_ov020_02280274.unk494 = 0;
        data_ov020_02280274.unk4cc = 1;
        data_ov020_02280674.unk82 = 0;
        data_ov020_02280274.unk590 = 0;
        func_ov020_02220d9c(0);
        data_ov020_02280274.unk490++;
        return 1;
    case 1:
        if (func_ov020_021dff78(effect)) {
            func_ov020_021ddbbc(effect->player, effect->slot, effect->id, effect->copy);
        }
        if (Card_GetType(effect->id) == 0x16 && effect->unk2_12 == 0) {
            int player;
            int slot;

            for (player = 0; player < 2; player++) {
                for (slot = 0; slot <= 10; slot++) {
                    if (func_ov020_021ca8b8(player, slot)->unkC != 0 &&
                            func_0202a61c(func_ov020_021ca8b8(player, slot)->id)) {
                        Ov020_QueueAddSlotEffect(player, slot, 0x161a, 2, effect->copy);
                    }
                }
            }
        }
        data_ov020_0227ff30.unk300_16 = 0;
        data_ov020_0227ff30.unk300_18 = 0;
        data_ov020_02280274.unk4ac = 0;
        data_ov020_02280274.unk4b0 = 0;
        data_ov020_02280274.unk490++;
        return 1;
    case 2:
        data_ov020_02280274.unk484 = effect;
        if (effect->unk2_15 || !Ov020_HasStartEffectHandler(effect)) {
            effect->unk2_15 = 1;
            data_ov020_02280274.unk490 += 2;
            return 1;
        }
        if (func_ov020_021e0760(effect)) {
            Ov020Effect payload[2];
            int size = sizeof(Ov020Effect);

            Ov020_CopyDuelBytes(&payload[0], effect, size);
            if (previous != 0) {
                Ov020_CopyDuelBytes(&payload[1], previous, size);
                size += sizeof(Ov020Effect);
            }
            Ov020_SendLinkMessage(0x1b, -1, payload, size);
        }
        data_ov020_02280274.unk490++;
        data_ov020_02280274.unk4b4 = 0;
    case 3:
        if (!func_ov020_021e0760(effect)) {
            int result = func_ov020_0222b748(effect, previous);

            if (result != 0) {
                effect->unk2_15 = (u16)(result > 0 ? 1 : 0);
                data_ov020_0227ff30.unk300_18 = 1;
            }
        }
        if (data_ov020_0227ff30.unk300_18) {
            if (effect->unk2_15) {
                data_ov020_02280274.unk490++;
            } else {
                data_ov020_02280274.unk490 = 6;
            }
        }
        return 1;
    case 4:
        data_ov020_02280274.unk484 = effect;
        if (effect->unk4_0 || !Ov020_HasChooseEffectHandler(effect)) {
            effect->unk4_0 = 1;
            data_ov020_02280274.unk490 += 2;
            return 1;
        }
        if (func_ov020_021e0760(effect)) {
            Ov020Effect payload[2];
            int size = sizeof(Ov020Effect);

            Ov020_CopyDuelBytes(&payload[0], effect, size);
            if (previous != 0) {
                Ov020_CopyDuelBytes(&payload[1], previous, size);
                size += sizeof(Ov020Effect);
            }
            Ov020_SendLinkMessage(0x19, -1, payload, size);
        }
        data_ov020_02280274.unk490++;
        data_ov020_02280274.unk4b4 = 0;
    case 5:
        if (!func_ov020_021e0760(effect)) {
            int result = func_ov020_0222b6bc(effect, previous);

            if (result != 0) {
                effect->unk4_0 = (u16)(result > 0 ? 1 : 0);
                data_ov020_0227ff30.unk300_16 = 1;
            }
        }
        if (data_ov020_0227ff30.unk300_16) {
            if (effect->unk4_0) {
                data_ov020_02280274.unk490++;
            } else {
                data_ov020_02280274.unk490 = 6;
            }
        }
        return 1;
    case 6:
        if (effect->unk2_15 && effect->unk4_0) {
            if (data_ov020_0228204c.unk9c8 != 0) {
                Ov020_SendLinkMessage(0x12, data_ov020_02280274.unk494, effect, sizeof(Ov020Effect));
            }
            if (effect->unk2_12 == 0) {
                int i;
                int player;
                int slot;

                if (Card_GetType(effect->id) == 0x17) {
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0228204c.unk9b0 ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (func_ov020_021c4a40(player, slot, 0x184f)) {
                                func_ov020_021ddc08(player, 0x184f, slot);
                                func_ov020_021dd8cc(effect->player, 1000, effect->player != player, 0x184f);
                            }
                        }
                    }
                } else if (Card_GetType(effect->id) == 0x16) {
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0228204c.unk9b0 ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (func_ov020_021c4a40(player, slot, 0x15fe)) {
                                func_ov020_021ddc08(player, 0x15fe, slot);
                                Ov020_QueueGainLifePoints(player, 500);
                            }
                        }
                    }
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0228204c.unk9b0 ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (func_ov020_021c4a40(player, slot, 0x171d)) {
                                func_ov020_021ddc08(player, 0x171d, slot);
                                func_ov020_021dd8cc(effect->player, 1000, effect->player != player, 0x171d);
                            }
                        }
                    }
                }
            }
            func_ov020_021bab9c(effect);
            data_ov020_02280274.unk494++;
            data_ov020_02280274.unk590++;
        } else {
            int i;

            if (effect->slot <= 10 &&
                    ((func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 1) & 1)) {
                Ov020_QueueCommand((effect->player ? 0x8000 : 0) | 0x38, effect->slot, 0, 0);
            }
            data_ov020_02280674.unk80--;
            if (data_ov020_02280674.unk80 == 0) {
                if (data_ov020_02280274.unk4c8 != 0) {
                    data_ov020_02280274.unk57c = 1;
                    data_ov020_02280274.unk580 = 0;
                }
                data_ov020_02280274.unk48c = 0;
                data_ov020_02280274.unk498 = 0;
                data_ov020_02280274.unk4cc = 0;
                return 1;
            }
            for (i = data_ov020_02280274.unk494; i < data_ov020_02280674.unk80; i++) {
                Ov020_CopyDuelBytes(&data_ov020_02280574[i], &data_ov020_02280574[i + 1],
                        sizeof(Ov020Effect));
            }
        }
        if (data_ov020_02280274.unk494 < data_ov020_02280674.unk80) {
            data_ov020_02280274.unk490 = 1;
            return 1;
        }
        data_ov020_02280274.unk490++;
    case 7:
        if (func_ov020_022285e0()) {
            return 1;
        }
        if (func_ov020_021ba614()) {
            return 1;
        }
        if (data_ov020_02280674.unk80 < 2) {
            data_ov020_02280274.unk490 = 11;
            return 1;
        }
        data_ov020_02280274.unk490++;
        return 1;
    case 8:
        for (; data_ov020_02280674.unk82 < data_ov020_02280674.unk80; data_ov020_02280674.unk82++) {
            int slot = data_ov020_02280576[data_ov020_02280674.unk82].slot;
            int player = data_ov020_02280576[data_ov020_02280674.unk82].player;

            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x11, slot, data_ov020_02280674.unk82 + 1, 0);
        }
        data_ov020_02280274.unk490 += 3;
        return 1;
    case 11:
        if (data_ov020_02280674.unk80 >= 16 || !func_ov020_021dfee0(last)) {
            break;
        }
        data_ov020_02280274.unk570 = 0;
        data_ov020_02280274.unk580 = 0;
        data_ov020_02280274.unk490++;
    case 12:
        if (func_ov020_021df8fc(last, 1 - last->player)) {
            if (data_ov020_02280274.unk580 != 0) {
                data_ov020_02280274.unk490 = 1;
            } else {
                data_ov020_02280274.unk490++;
            }
        }
        return 1;
    case 13:
        data_ov020_02280274.unk570 = 0;
        data_ov020_02280274.unk580 = 0;
        data_ov020_02280274.unk490++;
    case 14:
        if (func_ov020_021df8fc(last, last->player)) {
            if (data_ov020_02280274.unk580 != 0) {
                data_ov020_02280274.unk490 = 1;
            } else {
                data_ov020_02280274.unk490++;
            }
        }
        return 1;
    }
    data_ov020_02280274.unk48c = 0;
    data_ov020_02280274.unk498 = 1;
    data_ov020_02280274.unk49c = 0;
    data_ov020_02280674.unk82 = data_ov020_02280674.unk80;
    data_ov020_02280274.unk4cc = 0;
    data_ov020_02280274.unk4c8 = 0;
    data_ov020_02280274.unk57c = 0;
    return 1;
}
