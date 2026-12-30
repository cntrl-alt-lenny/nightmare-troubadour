typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int slot;
    int mode;
    int unkC;
    u32 id;
    u32 atk;
    u32 def;
    int destroy;
    int unk20;
    int unk24;
} Unk_0227f948;

typedef struct {
    u32 amount;
    int source;
    int slot;
    int target;
    int targetSlot;
} Unk_0227f998;

typedef struct {
    int player;
    int other;
    int direct;
    u8 padC[0x14 - 0xc];
    int unk14;
    u8 pad18[0x1c - 0x18];
    int slot;
    int otherSlot;
    int unk24;
    Unk_0227f948 sides[2];
    Unk_0227f998 damage[2];
} Ov020Battle;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[0x9ec - 0x9b4];
    int unk9ec;
    u32 unk9f0;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x28 - 4];
} Unk_0227f964;

typedef struct {
    u16 unk0;
    u16 unk2;
} BattleDetails;

#define EFFECT_ACTIVE(p, s) \
    (~((func_ov020_021ca8b8(p, s)->unk14 >> 1) & 1) & \
     (func_ov020_021ca8b8(p, s)->unkC & ~((func_ov020_021ca8b8(p, s)->unk14 >> 5) & 1)))

extern Unk_0228204c data_ov020_0228204c;
extern Ov020Battle gOv020_Battle;
extern Unk_0227f948 data_ov020_0227f948[];
extern Unk_0227f964 data_ov020_0227f950[];
extern Unk_0227f964 data_ov020_0227f95c[];
extern Unk_0227f964 data_ov020_0227f960[];
extern Unk_0227f964 data_ov020_0227f964[];

extern int func_ov020_02232b2c(void);
extern void Ov020_RefreshBattleStats(int apply);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c63d4(int a, int b, int c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void Ov020_CalculateLiveBattleDamage(int apply);

int func_ov020_0222fdc8(int player) {
    int other = gOv020_Battle.other;
    Unk_0227f948 *attacker = &data_ov020_0227f948[player];
    Unk_0227f948 *target = &data_ov020_0227f948[1 - player];

    switch (data_ov020_0228204c.unk9f0) {
    case 0:
        if (func_ov020_02232b2c()) {
            data_ov020_0228204c.unk9ec = 11;
            data_ov020_0228204c.unk9f0 = 0;
            return 0;
        }
        Ov020_RefreshBattleStats(0);
        if (EFFECT_ACTIVE(player, gOv020_Battle.slot)) {
            switch (attacker->id) {
            case 0x1184:
                if (gOv020_Battle.direct == 0 &&
                        func_ov020_021c63d4(other, gOv020_Battle.otherSlot, 6)) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x1397:
                if (gOv020_Battle.direct == 0 &&
                        func_ov020_021c63d4(other, gOv020_Battle.otherSlot, 2)) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x1507:
                if (gOv020_Battle.direct != 0) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x1508:
                if (gOv020_Battle.direct == 0) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x17ed:
                if (gOv020_Battle.direct == 0 &&
                        func_ov020_021c63d4(other, gOv020_Battle.otherSlot, 1)) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x182c:
                if (gOv020_Battle.direct == 0 && player != other) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id,
                            (u16)(2 | ((u8)((other != data_ov020_0228204c.unk9b0) + 2) << 4)), 0);
                }
                break;
            }
        }
        if (Ov020_SlotHasEffect(player, 11, 0x1512)) {
            Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x1512, 2, 0);
        }
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 1:
        if (gOv020_Battle.direct == 0) {
            if (EFFECT_ACTIVE(other, gOv020_Battle.otherSlot)) {
                switch (target->id) {
                case 0x10c6:
                    if (func_ov020_021c63d4(player, gOv020_Battle.slot, 1)) {
                        func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x1397:
                    if (func_ov020_021c63d4(player, gOv020_Battle.slot, 2)) {
                        func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x1508:
                    func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    break;
                case 0x1621:
                    if (data_ov020_0228204c.unk9b0 != other) {
                        func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x1749:
                    if (func_ov020_021ca8b8(other, gOv020_Battle.otherSlot)->unk8 != 0) {
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id, 1, 0);
                    }
                    break;
                case 0x17ed:
                    if (func_ov020_021c63d4(player, gOv020_Battle.slot, 1)) {
                        func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x182c:
                    if (player != other) {
                        func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id,
                                (u16)(2 | ((u8)((player != data_ov020_0228204c.unk9b0) + 2) << 4)), 0);
                    }
                    break;
                }
            }
            if (Ov020_SlotHasEffect(player, 11, 0x1512)) {
                Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x1512, 2, 0);
            }
        }
        if (gOv020_Battle.direct == 0 && target->id == 0x129a && target->mode == 0 &&
                player != other) {
            func_ov020_021e04ec(((other << 31) & 0x80000000) | 0x200000 |
                    ((gOv020_Battle.otherSlot << 16) & 0x1f0000) | (target->id & 0xffff),
                    (u16)(func_ov020_021ca8b8(other, gOv020_Battle.otherSlot)->player +
                          func_ov020_021ca8b8(other, gOv020_Battle.otherSlot)->index * 2), 0);
        }
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 2:
        if (func_ov020_02232b2c()) {
            data_ov020_0228204c.unk9ec = 11;
            data_ov020_0228204c.unk9f0 = 0;
            return 0;
        }
        Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x15,
                gOv020_Battle.sides[0].id, gOv020_Battle.sides[1].id, 0);
        Ov020_RefreshBattleStats(1);
        if (gOv020_Battle.unk14 == 0) {
            BattleDetails details;

            details.unk0 = data_ov020_0227f95c[player].unk0;
            details.unk2 = data_ov020_0227f950[1 - player].unk0 != 0
                ? data_ov020_0227f960[1 - player].unk0 : data_ov020_0227f95c[1 - player].unk0;
            func_ov020_02220e5c(13, *(u32 *)&details);
        }
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 3:
        if (func_ov020_02232b2c()) {
            data_ov020_0228204c.unk9ec = 11;
            data_ov020_0228204c.unk9f0 = 0;
            return 0;
        }
        Ov020_RefreshBattleStats(0);
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 4:
        Ov020_CalculateLiveBattleDamage(1);
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 5: {
        u16 amounts[2];
        int i;
        int j;
        int damaged;
        int otherDamaged;

        for (i = 0; i < 2; i++) {
            amounts[i] = 0;
            for (j = 0; j < 2; j++) {
                if (gOv020_Battle.damage[j].target == gOv020_Battle.sides[i].player &&
                        gOv020_Battle.damage[j].targetSlot == gOv020_Battle.sides[i].slot &&
                        gOv020_Battle.damage[j].amount != 0) {
                    amounts[i] = gOv020_Battle.damage[j].amount > 0xffff
                        ? 0xffff : gOv020_Battle.damage[j].amount;
                }
            }
        }
        otherDamaged = amounts[1] != 0;
        damaged = amounts[0] != 0;
        Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x16, amounts[0], amounts[1],
                (u8)((gOv020_Battle.sides[0].mode & 1) |
                     ((gOv020_Battle.sides[0].destroy & 1) << 1) |
                     (damaged << 2)) |
                ((u8)((gOv020_Battle.sides[1].mode & 1) |
                      ((gOv020_Battle.sides[1].destroy & 1) << 1) |
                      (otherDamaged << 2)) << 8));
        data_ov020_0228204c.unk9f0++;
        return 0;
    }
    case 6:
        if (data_ov020_0227f964[gOv020_Battle.player].unk0 != 0) {
            Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x20, gOv020_Battle.slot, 0, 0);
        }
        if (data_ov020_0227f964[1 - gOv020_Battle.player].unk0 != 0) {
            Ov020_QueueCommand((gOv020_Battle.other ? 0x8000 : 0) | 0x20,
                    gOv020_Battle.otherSlot, 1, 0);
        }
        return 1;
    }
    return 1;
}
