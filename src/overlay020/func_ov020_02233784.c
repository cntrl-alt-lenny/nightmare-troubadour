typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x2c];
    u32 unk9E0;
    u32 unk9E4;
    u32 unk9E8;
    u8 pad9EC[0x18];
    int unkA04;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef int (*PhaseStep)(int player);

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern int gOv020_PlayerTypes[];
extern PhaseStep data_ov020_0227c670[];
extern PhaseStep data_ov020_0227c62c[];
extern PhaseStep data_ov020_0227c618[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CheckLastTurnLoneSide(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void func_ov020_021d3d54(int player, int slot, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(const char *text);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021bdaa4(int player, int slot);
extern int func_ov020_021bda38(int player, int slot);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021c006c(int player, int slot, int cardId, int sourceSlot, int check);
extern int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_RemoveOwnSlotFromPlay(int player, int slot, int flags);

int func_ov020_02233784(void) {
    char text[0x100];
    int i;
    int j;
    int player = data_ov020_0228204c.unk9B0;
    int skip = (func_ov020_021ca8b8(player, 0xb)->unk14 >> 23) & 1;

    if (data_ov020_0228204c.unk9E0 != 0 && Ov020_CheckLastTurnLoneSide(player) == 0) {
        return 0;
    }

    switch (data_ov020_0228204c.unk9E0) {
    case 0:
        if (skip == 0) {
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x10, 0, 0, 0);
        }
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E4 = 0;
        data_ov020_0228204c.unk9E8 = 0;
        return 0;

    case 1:
        if (skip == 0) {
            func_ov020_02220e5c(5, 0);
        }
        data_ov020_0228204c.unk9E0++;
        return 0;

    case 2:
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E4 = 0;
        data_ov020_0228204c.unk9E8 = 5;
        /* fall through */
    case 3:
        for (; data_ov020_0228204c.unk9E8 < 10; data_ov020_0228204c.unk9E8++) {
            int slot = data_ov020_0228204c.unk9E8;
            int cardId = func_ov020_021ca8b8(player, slot)->unk0;

            if (cardId != 0 && func_ov020_021ca8b8(player, slot)->unkC != 0) {
                switch (cardId) {
                case 0xfee:
                    if (((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) == 0) {
                        func_ov020_021d3d54(player, slot, 1);
                        data_ov020_0228204c.unk9E8++;
                        return 0;
                    }
                    break;
                case 0x150e:
                    switch (data_ov020_0228204c.unk9E4) {
                    case 0:
                        func_ov020_021ddc08(player, cardId, data_ov020_0228204c.unk9E8);
                        data_ov020_0228204c.unk9E4++;
                        break;
                    case 1:
                        if (data_ov020_02281058[player & 1].unk0 != 0) {
                            if (gOv020_PlayerTypes[player] == 1) {
                                data_ov020_0228204c.unkA04 = 1;
                            } else {
                                Ov020_FormatText(text, 0xee, Card_GetName(cardId));
                                Ov020_AskYesNo(text);
                            }
                        } else {
                            data_ov020_0228204c.unkA04 = 0;
                        }
                        data_ov020_0228204c.unk9E4++;
                        break;
                    case 2:
                        if (data_ov020_0228204c.unkA04 != 0) {
                            Ov020_RequestDiscard(player, 1, 0, 0);
                        } else {
                            Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                        }
                        data_ov020_0228204c.unk9E4 = 0;
                        data_ov020_0228204c.unk9E8++;
                        break;
                    }
                    return 0;
                }
            }
        }
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E8 = 5;
        /* fall through */
    case 4:
        for (; data_ov020_0228204c.unk9E8 < 10; data_ov020_0228204c.unk9E8++) {
            int slot = data_ov020_0228204c.unk9E8;

            if (func_ov020_021ca8b8(1 - player, slot)->unk0 != 0 && func_ov020_021ca8b8(1 - player, slot)->unkC != 0) {
                switch (func_ov020_021ca8b8(1 - player, slot)->unk0) {
                case 0x1102:
                    func_ov020_021d3d54(1 - player, slot, 1);
                    if (skip == 0 && func_ov020_021bdaa4(1 - player, slot) + 1 == 3) {
                        Ov020_DestroySlotBySourceId(1 - player, slot, 0, 0);
                    }
                    data_ov020_0228204c.unk9E8++;
                    return 0;
                case 0x1400:
                    func_ov020_021d3d54(1 - player, slot, 1);
                    if (skip == 0 && func_ov020_021bdaa4(1 - player, slot) + 1 == 2) {
                        Ov020_DestroySlotBySourceId(1 - player, slot, 0, 0);
                    }
                    data_ov020_0228204c.unk9E8++;
                    return 0;
                }
            }
        }
        data_ov020_0228204c.unk9E0++;
        return 0;

    case 5: {
        for (i = 0; i < 2; i++) {
            int owner = player ^ i;
            int slot;

            for (slot = 5; slot < 10; slot++) {
                if (func_ov020_021ca8b8(owner, slot)->unk0 == 0x149d && func_ov020_021ca8b8(owner, slot)->unkC != 0) {
                    int equipped = Ov020_GetEquippedSlot(owner, slot);
                    int targetPlayer = equipped & 0xff;
                    int targetSlot = (equipped >> 8) & 0xff;

                    if (targetPlayer == player) {
                        func_ov020_021d3d54(owner, slot, 1);
                        if (skip == 0 && ((func_ov020_021ca8b8(owner, slot)->unk14 >> 5) & 1) == 0 &&
                            func_ov020_021bdaa4(owner, slot) == 1) {
                            int destroyed = 0;

                            func_ov020_021ddc08(owner, 0x149d, slot);
                            func_ov020_021ca8b8(owner, slot)->unk0 = 0;
                            if (func_ov020_021c006c(targetPlayer, targetSlot, 0x149d, slot, 1) != 0) {
                                destroyed = Ov020_DestroySlotBySourceId(targetPlayer, targetSlot,
                                                                        owner != targetPlayer, 0x149d);
                            }
                            func_ov020_021ca8b8(owner, slot)->unk0 = 0x149d;
                            if (destroyed != 0) {
                                Ov020_ReturnSlotToHandBySourceCardId(owner, slot, 0, 0);
                            }
                        }
                    }
                }
            }
        }
        data_ov020_0228204c.unk9E0++;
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
                u16 cardId = func_ov020_021ca8b8(owner, slot)->unk0;

                if (cardId != 0) {
                    destroy = 0;
                    remove = 0;
                    opposing = 0;
                    if (owner == player) {
                        count = func_ov020_021bda38(owner, slot);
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
        data_ov020_0228204c.unk9E0++;
        return 0;
    }

    case 7:
        if (skip != 0) {
            return 1;
        }
        data_ov020_0228204c.unk9E0 = 10;
        /* fall through */
    case 10:
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E4 = 0;
        data_ov020_0228204c.unk9E8 = 0;
        /* fall through */
    case 11:
        while (data_ov020_0228204c.unk9E4 < 0x15) {
            if (data_ov020_0227c670[data_ov020_0228204c.unk9E4](player) == 0) {
                return 0;
            }
            data_ov020_0228204c.unk9E4++;
            data_ov020_0228204c.unk9E8 = 0;
        }
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E4 = 0;
        data_ov020_0228204c.unk9E8 = 0;
        return 0;

    case 12: {
        u32 i;

        for (i = 0; i < 7; i++) {
            if (data_ov020_0227c62c[i](player) == 0) {
                return 0;
            }
        }
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E4 = 0;
        data_ov020_0228204c.unk9E8 = 0;
        return 0;
    }

    case 13:
        while (data_ov020_0228204c.unk9E4 < 5) {
            if (data_ov020_0227c618[data_ov020_0228204c.unk9E4](player) == 0) {
                return 0;
            }
            data_ov020_0228204c.unk9E4++;
            data_ov020_0228204c.unk9E8 = 0;
        }
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E4 = 0;
        data_ov020_0228204c.unk9E8 = 0;
        return 0;
    }
    return 1;
}
