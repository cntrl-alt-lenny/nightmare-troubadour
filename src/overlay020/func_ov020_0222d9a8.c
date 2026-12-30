typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x9ec - 0x9b4];
    int unk9EC;
    int unk9F0;
} Unk_0228204c;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x414 - 0x18];
    Ov020CardWord unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

#define PLAYER_BIT(player) (((player) << 31) & 0x80000000)

extern Unk_0228204c data_ov020_0228204c;
extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_02220e5c(int event, u32 details);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov020_FindFreeSpellZone(int player);
extern u32 Ov020_FindCard(u32 copy);
extern void func_ov020_021d4654(int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp, int battlePosition);
extern void func_ov020_021d6554(int player, u16 source, u16 target, int kind);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int Card_IsMonster(int id);
extern int func_ov020_021bea3c(int player, int slot);
extern unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);

int func_ov020_0222d9a8(int turnPlayer) {
    int mask;
    int i;
    int player;
    int slot;
    int id;

    switch (data_ov020_0228204c.unk9F0) {
    case 0:
        func_ov020_02220e5c(0x17, 0);
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 1:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.unk9B0 ^ i;
            for (slot = 0; slot < 5; slot++) {
                id = func_ov020_021ca8b8(player, slot)->card.id;
                if (id == 0x1419 || id == 0x1566 || id == 0x15d2) {
                    if ((~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                         (func_ov020_021ca8b8(player, slot)->unkC &
                          ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) != 0 &&
                        Ov020_SlotHasEffect(player, slot, 0x14d6) != 0 &&
                        func_ov020_021ca8b8(player, slot)->unk8 == 0) {
                        Ov020_QueueRemoveSlotEffect(player, slot, 0x14d6, 1);
                        func_ov020_021ddc08(player, id, slot);
                        func_ov020_021d5df0(player, slot, 0, 0, 0);
                        Ov020_QueueAddSlotEffect(player, slot, 0x1419, 0x22, 0);
                    }
                }
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 2:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.unk9B0 ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_SlotHasEffect(player, slot, 0x1392) != 0) {
                    Ov020_QueueShowCardEffect(player, 0x1392);
                    Ov020_DestroySlotBySourceId(player, slot, 1, 0x1392);
                }
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 3:
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < 5; slot++) {
                u16 cardId = func_ov020_021ca8b8(player, slot)->card.id;

                if (cardId == 0x12a6 && func_ov020_021ca8b8(player, slot)->unkC != 0) {
                    int value = Ov020_GetSlotEffectValue(player, slot, 0x12a6);

                    if (value >= 0) {
                        int owner = ((u16)value >> 8) & 0xff;
                        int zone = Ov020_FindFreeSpellZone(owner);
                        int copy = value & 0xff;
                        u32 found = Ov020_FindCard(copy);
                        int foundPlayer = found & 0xff;

                        if (zone >= 0 && (((u16)found >> 8) & 0xff) == 0xe) {
                            func_ov020_021ddc08(player, cardId, slot);
                            func_ov020_021d4654(foundPlayer, 0xe, copy, owner, zone, 1, 0);
                            func_ov020_021d6554(owner, (u8)owner | ((u8)zone << 8), (u8)player | ((u8)slot << 8), 0xc);
                            Ov020_QueueRemoveSlotEffect(player, slot, 0x12a6, 0);
                            return 0;
                        }
                    }
                }
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 4:
        for (player = 0; player < 2; player++) {
            if (Ov020_SlotHasEffect(player, 0xb, 0x1415) != 0) {
                if (func_ov020_021e04ec(PLAYER_BIT(player) | 0x500000 | 0x1415, 0, 0) == 0) {
                    Ov020_QueueRemoveSlotEffect(player, 0xb, 0x1415, 0);
                }
                return 0;
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 5:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.unk9B0 ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (func_ov020_021ca8b8(player, slot)->card.id != 0) {
                    Ov020_QueueRemoveSlotEffect(player, slot, 0x12e2, 1);
                }
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 6:
        mask = 0;
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.unk9B0 ^ i;
            for (slot = 0; slot < 5; slot++) {
                id = func_ov020_021ca8b8(player, slot)->card.id;
                if (id != 0 && Card_IsMonster(id) == 0 && func_ov020_021bea3c(player, slot) == 0 &&
                    Ov020_SlotHasEffect(player, slot, 0x1362) != 0) {
                    mask |= 1 << (player * 16 + slot);
                }
            }
        }
        Ov020_DestroySlotsBySourceCardId(1 - turnPlayer, 0x1362, mask);
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 7:
        if (Ov020_SlotHasEffect(turnPlayer, 0xb, 0x1512) != 0) {
            int mask = 0;

            for (i = 0; i < 2; i++) {
                player = data_ov020_0228204c.unk9B0 ^ i;
                for (slot = 0; slot < 5; slot++) {
                    if (func_ov020_021ca8b8(player, slot)->card.id != 0 &&
                        Ov020_SlotHasEffect(player, slot, 0x1512) != 0) {
                        mask |= 1 << (player * 16 + slot);
                    }
                }
            }
            if (mask != 0) {
                Ov020_QueueShowCardEffect(turnPlayer, 0x1512);
                Ov020_DestroySlotsBySourceCardId(turnPlayer, 0x1512, mask);
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 8:
        player = 1 - turnPlayer;
        i = 0;
        if (i < data_ov020_02281060[player & 1].unk0) {
            do {
                if (data_ov020_0228104c[player & 1].unk414[i].id == 0x1571) {
                    if (func_ov020_021e04ec(PLAYER_BIT(player) | 0x4e0000 | 0x1571,
                            (u16)(data_ov020_0228104c[player & 1].unk414[i].player +
                                  data_ov020_0228104c[player & 1].unk414[i].index * 2), 0) != 0) {
                        return 0;
                    }
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].unk14);
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    }
    Ov020_QueueRemoveSlotEffect(turnPlayer, 0xb, 0x1469, 1);
    if (Ov020_SlotHasEffect(turnPlayer, 0xb, 0x11ed) != 0) {
        Ov020_QueueRemoveSlotEffect(turnPlayer, 0xb, 0x11ed, 1);
        data_ov020_0228204c.unk9EC = 0;
        data_ov020_0228204c.unk9F0 = 0;
        return 0;
    }
    return 1;
}
