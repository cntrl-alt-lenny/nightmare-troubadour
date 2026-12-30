typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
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
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
    int unk24;
    Unk_0227f948 sides[2];
    Unk_0227f998 damage[2];
} Ov020Battle;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[0x9b8 - 0x9b4];
    int unk9b8;
} Unk_0228204c;

extern Ov020Battle gOv020_Battle;
extern Unk_0227f948 data_ov020_0227f948[];
extern Unk_0227f998 data_ov020_0227f998[];
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021b7a84(Unk_0227f948 *source, Unk_0227f948 *target, int amount);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021bcd2c(int player, int slot, int sourceId, int sourcePlayer);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int func_ov020_021c2d98(int cardId);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c6c60(int player, int slot);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021c63d4(int a, int b, int c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int func_0202b314(int id);
extern int func_ov020_021bce40(int player, int slot, int sourceId);
extern u16 Ov020_GetCaptureSource(int player, int slot);
extern u16 func_ov020_021bc6d8(int player, int slot, int requireActive);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Card_IsEffectMonster(int id);
extern int func_ov020_021bce70(int player, int slot, int sourceId);

void func_ov020_021b6430(int apply, int cached) {
    int player = gOv020_Battle.player;
    int other = gOv020_Battle.other;
    Unk_0227f948 *attacker = &data_ov020_0227f948[player];
    Unk_0227f948 *target = &data_ov020_0227f948[1 - player];
    int attackerNegated = (func_ov020_021ca8b8(player, gOv020_Battle.slot)->unk14 >> 5) & 1;
    int targetNegated = gOv020_Battle.direct != 0
        ? 0 : (func_ov020_021ca8b8(other, gOv020_Battle.otherSlot)->unk14 >> 5) & 1;
    int i;

    for (i = 0; i < 2; i++) {
        gOv020_Battle.sides[i].destroy = 0;
        gOv020_Battle.sides[i].unk20 = 0;
        gOv020_Battle.sides[i].unk24 = 0;
        gOv020_Battle.damage[i].amount = 0;
    }

    if (gOv020_Battle.direct != 0) {
        func_ov020_021b7a84(attacker, 0, attacker->atk);
    } else {
        int attack = attacker->atk;
        int defense = target->mode != 0 ? target->def : target->atk;

        if (attack == defense) {
            if (target->mode == 0 && attack > 0) {
                attacker->destroy = 1;
                target->destroy = 1;
            }
        } else if (attack > defense) {
            int amount = attack - defense;

            if (target->mode == 0) {
                func_ov020_021b7a84(attacker, target, amount);
            } else {
                int pierce = 0;

                if (attackerNegated == 0) {
                    switch (attacker->id) {
                    case 0x139f:
                    case 0x1416:
                    case 0x14d6:
                    case 0x1588:
                    case 0x1651:
                    case 0x168b:
                    case 0x16ff:
                        pierce = 1;
                        break;
                    case 0x154c:
                        pierce = Ov020_SlotHasEffect(player, gOv020_Battle.slot, attacker->id);
                        break;
                    }
                }
                if (Ov020_SlotHasEffect(player, 0xb, 0x15f2) != 0) {
                    pierce = 1;
                }
                switch (func_ov020_021c6c50(player, gOv020_Battle.slot)) {
                case 0xb:
                case 0xc:
                case 0x10:
                    if (func_ov020_021c45c8(player, 0x16fc) != 0) {
                        pierce = 1;
                    }
                    break;
                case 1:
                    if (func_ov020_021c45c8(player, 0x14e3) != 0) {
                        pierce = 1;
                    }
                    break;
                }
                switch (attacker->id) {
                case 0xfcb:
                case 0xfcc:
                case 0x147b:
                    if (func_ov020_021c45c8(player, 0x187d) != 0) {
                        pierce = 1;
                    }
                    break;
                }
                if (pierce != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1408, player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1625, player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1496, player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x15ce, player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1620, player) != 0) {
                    if (player != other) {
                        func_ov020_021b7a84(attacker, target, amount);
                    } else {
                        func_ov020_021b7a84(attacker, 0, amount);
                    }
                }
                if (func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1408, 1 - player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1625, 1 - player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1496, 1 - player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x15ce, 1 - player) != 0 ||
                        func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1620, 1 - player) != 0) {
                    func_ov020_021b7a84(attacker, attacker, amount);
                }
            }
            target->destroy = 1;
        } else {
            int amount = defense - attack;

            if (target->mode != 0 && Ov020_SlotHasEffect(1 - player, 0xb, 0x1883) != 0) {
                amount *= 2;
            }
            func_ov020_021b7a84(target, attacker, amount);
            if (target->mode == 0) {
                attacker->destroy = 1;
            } else if (apply != 0) {
                if (Ov020_SlotHasEffect(1 - player, 0xb, 0x1493) != 0) {
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x1493, 4, 0);
                }
                if (Ov020_SlotHasEffect(1 - player, 0xb, 0x1883) != 0) {
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x1883, 4, 0);
                }
                if (func_ov020_021c45c8(1 - player, 0x162e) != 0) {
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x162e, 4, 0);
                }
            }
        }
    }

    if (func_ov020_021bc208(player, 0xb, 0x151e, 4) != 0) {
        for (i = 0; i < 2; i++) {
            gOv020_Battle.damage[i].amount = 0;
        }
    }

    for (i = 0; i < 2; i++) {
        Unk_0227f998 *damage = &data_ov020_0227f998[i];

        if (damage->amount == 0) {
            continue;
        }
        if (damage->source != damage->target &&
                ((func_ov020_021ca8b8(damage->target, 0xb)->unk14 >> 22) & 1) != 0) {
            damage->amount = 0;
            continue;
        }
        if (damage->source == player &&func_ov020_021c2d98(0x10f4) != 0 &&
                func_ov020_021c45c8(damage->target, 0x13f7) != 0) {
            damage->amount = 0;
            continue;
        }
        if (Ov020_CountActiveCards(0x175e) != 0) {
            if (damage->target == player &&
                    func_ov020_021c6c50(player, attacker->slot) == 0x11) {
                damage->amount = 0;
                continue;
            }
            if (damage->target == other &&
                    func_ov020_021c6c50(other, target->slot) == 0x11) {
                damage->amount = 0;
                continue;
            }
        }
        if (Ov020_SlotHasEffect(damage->target, 0xb, 0x18aa) != 0) {
            damage->amount = 0;
            continue;
        }
        if (Ov020_CountMonsters(damage->target) != 0 &&
                func_ov020_021c45c8(damage->target, 0x17fe) != 0) {
            damage->amount = 0;
            continue;
        }
        if (damage->source != damage->target &&
                Ov020_SlotHasEffect(damage->target, 0xb, 0x1805) != 0) {
            damage->amount = 0;
        }
    }

    if (attacker->atk == target->atk) {
        if (func_ov020_021c45c8(player, 0x15ec) != 0) {
            attacker->destroy = 0;
        }
        if (func_ov020_021c45c8(other, 0x15ec) != 0) {
            target->destroy = 0;
        }
    }

    if (gOv020_Battle.direct != 0) {
        if (attackerNegated == 0) {
            switch (attacker->id) {
            case 0x1750:
                gOv020_Battle.damage[0].amount *= 2;
                break;
            case 0x1500:
            case 0x168d:
                gOv020_Battle.damage[0].amount = (gOv020_Battle.damage[0].amount + 1) / 2;
                break;
            }
        }
        if (gOv020_Battle.damage[0].amount != 0 &&
                Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x16a3) != 0) {
            gOv020_Battle.damage[0].amount = 400;
        }
        if (gOv020_Battle.damage[0].amount != 0 &&
                func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x1663, player) != 0) {
            gOv020_Battle.damage[0].amount = 1000;
        }
        if (gOv020_Battle.damage[0].amount != 0 &&
                Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x1890) != 0) {
            gOv020_Battle.damage[0].amount = 0;
        }
    } else {
        if (attackerNegated == 0) {
            switch (attacker->id) {
            case 0x12ac:
                if (func_ov020_021c6c60(other, gOv020_Battle.otherSlot) <= 7) {
                    attacker->destroy = 0;
                }
                break;
            case 0x13cb:
                if (data_ov020_0228204c.unk9b0 == player && data_ov020_0228204c.unk9b8 == 3) {
                    attacker->destroy = 0;
                    for (i = 0; i < 2; i++) {
                        if (player == gOv020_Battle.damage[i].target &&
                                attacker->slot == gOv020_Battle.damage[i].targetSlot) {
                            gOv020_Battle.damage[i].amount = 0;
                        }
                    }
                }
                break;
            case 0x147c:
                if (target->atk >= 1900) {
                    attacker->destroy = 0;
                }
                break;
            case 0x14ac:
                if (Ov020_GetEquippedSlot(player, gOv020_Battle.slot) != 0xffff) {
                    attacker->destroy = 0;
                }
                break;
            case 0x1596:
            case 0x1598:
            case 0x1645:
            case 0x1770:
                attacker->destroy = 0;
                break;
            case 0x1140:
                if (func_ov020_021c63d4(other, gOv020_Battle.otherSlot, 2) != 0 && apply != 0) {
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id, 1, 0);
                }
                break;
            case 0x14af:
            case 0x1642:
                for (i = 0; i < 2; i++) {
                    if (player == gOv020_Battle.damage[i].target) {
                        gOv020_Battle.damage[i].amount = 0;
                    }
                }
                break;
            case 0x14e9:
                if (attacker->atk == target->atk) {
                    attacker->destroy = 0;
                }
                break;
            case 0x1500:
            case 0x168d:
                for (i = 0; i < 2; i++) {
                    if (player == gOv020_Battle.damage[i].source &&
                            attacker->slot == gOv020_Battle.damage[i].slot &&
                            1 - player == gOv020_Battle.damage[i].target) {
                        gOv020_Battle.damage[i].amount = (gOv020_Battle.damage[i].amount + 1) / 2;
                    }
                }
                break;
            case 0x170d:
                switch (func_ov020_021c6c50(other, gOv020_Battle.otherSlot)) {
                case 2:
                case 3:
                    if (apply != 0) {
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id, 1, 0);
                    }
                    break;
                }
                break;
            case 0x1743:
                if (func_ov020_021ca8b8(player, gOv020_Battle.slot)->unk8 == 0) {
                    attacker->destroy = 0;
                    if (apply != 0) {
                        func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot,
                                (u16)((u8)player | ((u8)gOv020_Battle.slot << 8)), 6, 0);
                    }
                }
                break;
            case 0x182b:
                target->unk24 = func_0202b314(target->id) == 1 ? 1 : 0;
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            if (player == gOv020_Battle.damage[i].source &&
                    attacker->slot == gOv020_Battle.damage[i].slot &&
                    gOv020_Battle.damage[i].amount != 0) {
                if (func_ov020_021bcd2c(player, attacker->slot, 0x1663,
                        1 - gOv020_Battle.damage[i].target) != 0) {
                    gOv020_Battle.damage[i].amount = 1000;
                }
                if (player != gOv020_Battle.damage[i].target &&
                        Ov020_SlotHasEffect(player, attacker->slot, 0x1890) != 0) {
                    gOv020_Battle.damage[i].amount = 0;
                }
            }
        }
        if (player != other && ((func_ov020_021ca8b8(player, 0xb)->unk14 >> 22) & 1) != 0) {
            attacker->destroy = 0;
        }
        if (player != other && Ov020_SlotHasEffect(player, 0xb, 0x1805) != 0) {
            attacker->destroy = 0;
        }
        if (func_ov020_021bce40(player, gOv020_Battle.slot, 0x150a) != 0) {
            attacker->destroy = 0;
        }
        if (func_ov020_021bce40(player, gOv020_Battle.slot, 0x17ff) != 0) {
            attacker->destroy = 0;
        }
        if (cached == 0 && attacker->destroy != 0 && attackerNegated == 0 &&
                Ov020_GetCaptureSource(player, gOv020_Battle.slot) != 0xffff) {
            attacker->destroy = 0;
            if (apply != 0) {
                Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x1281, 1, 0);
            }
        }
        if (cached == 0 && attacker->destroy != 0 &&
                func_ov020_021bc6d8(player, gOv020_Battle.slot, 1) != 0xffff) {
            attacker->destroy = 0;
            if (apply != 0) {
                Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x15b3, 1, 0);
            }
        }
        if (Ov020_SlotHasEffectValue(player, gOv020_Battle.slot, 0x15ff, 1) != 0) {
            target->unk24 = Card_IsEffectMonster(target->id);
        }
        if (func_ov020_021bcd2c(player, gOv020_Battle.slot, 0x165f, other ^ 1) != 0) {
            target->unk24 = Card_IsEffectMonster(target->id);
        }

        if (targetNegated == 0) {
            switch (target->id) {
            case 0x12ac:
                if (func_ov020_021c6c60(player, gOv020_Battle.slot) <= 7) {
                    target->destroy = 0;
                }
                break;
            case 0x13cb:
                if (data_ov020_0228204c.unk9b0 == other && data_ov020_0228204c.unk9b8 == 3) {
                    target->destroy = 0;
                    for (i = 0; i < 2; i++) {
                        if (other == gOv020_Battle.damage[i].target &&
                                target->slot == gOv020_Battle.damage[i].targetSlot) {
                            gOv020_Battle.damage[i].amount = 0;
                        }
                    }
                }
                break;
            case 0x147c:
                if (attacker->atk >= 1900) {
                    target->destroy = 0;
                }
                break;
            case 0x14ac:
                if (Ov020_GetEquippedSlot(other, gOv020_Battle.otherSlot) != 0xffff) {
                    target->destroy = 0;
                }
                break;
            case 0x1596:
            case 0x1598:
            case 0x1645:
            case 0x1770:
                target->destroy = 0;
                break;
            case 0x14af:
            case 0x1642:
                for (i = 0; i < 2; i++) {
                    if (other == gOv020_Battle.damage[i].target) {
                        gOv020_Battle.damage[i].amount = 0;
                    }
                }
                break;
            case 0x14e9:
                if (attacker->atk == target->atk) {
                    target->destroy = 0;
                }
                break;
            case 0x1292:
                for (i = 0; i < 2; i++) {
                    if (1 - other == gOv020_Battle.damage[i].target) {
                        gOv020_Battle.damage[i].amount *= 2;
                    }
                }
                break;
            case 0x1500:
            case 0x168d:
                for (i = 0; i < 2; i++) {
                    if (other == gOv020_Battle.damage[i].source &&
                            target->slot == gOv020_Battle.damage[i].slot &&
                            1 - other == gOv020_Battle.damage[i].target) {
                        gOv020_Battle.damage[i].amount = (gOv020_Battle.damage[i].amount + 1) / 2;
                    }
                }
                break;
            case 0x170d:
                switch (func_ov020_021c6c50(player, gOv020_Battle.slot)) {
                case 2:
                case 3:
                    if (apply != 0) {
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id, 1, 0);
                    }
                    break;
                }
                break;
            case 0x1743:
                if (func_ov020_021ca8b8(other, gOv020_Battle.otherSlot)->unk8 == 0) {
                    target->destroy = 0;
                    if (apply != 0) {
                        func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot,
                                (u16)((u8)other | ((u8)gOv020_Battle.otherSlot << 8)), 6, 0);
                    }
                }
                break;
            case 0x182b:
                attacker->unk24 = func_0202b314(attacker->id) == 1 ? 1 : 0;
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            if (other == gOv020_Battle.damage[i].source &&
                    target->slot == gOv020_Battle.damage[i].slot &&
                    gOv020_Battle.damage[i].amount != 0) {
                if (func_ov020_021bcd2c(other, target->slot, 0x1663,
                        1 - gOv020_Battle.damage[i].target) != 0) {
                    gOv020_Battle.damage[i].amount = 1000;
                }
                if (other != gOv020_Battle.damage[i].target &&
                        Ov020_SlotHasEffect(other, target->slot, 0x1890) != 0) {
                    gOv020_Battle.damage[i].amount = 0;
                }
            }
        }
        if (player != other && ((func_ov020_021ca8b8(other, 0xb)->unk14 >> 22) & 1) != 0) {
            target->destroy = 0;
        }
        if (player != other && Ov020_SlotHasEffect(other, 0xb, 0x1805) != 0) {
            target->destroy = 0;
        }
        if (func_ov020_021bce40(other, gOv020_Battle.otherSlot, 0x150a) != 0) {
            target->destroy = 0;
        }
        if (func_ov020_021bce40(other, gOv020_Battle.otherSlot, 0x17ff) != 0) {
            target->destroy = 0;
        }
        if (cached == 0 && target->destroy != 0 && targetNegated == 0 &&
                Ov020_GetCaptureSource(other, gOv020_Battle.otherSlot) != 0xffff) {
            target->destroy = 0;
            if (apply != 0) {
                Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x1281, 1, 0);
            }
        }
        if (cached == 0 && target->destroy != 0 &&
                func_ov020_021bc6d8(other, gOv020_Battle.otherSlot, 1) != 0xffff) {
            target->destroy = 0;
            if (apply != 0) {
                Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x15b3, 1, 0);
            }
        }
        if (func_ov020_021bcd2c(other, gOv020_Battle.otherSlot, 0x165f, player ^ 1) != 0) {
            attacker->unk24 = Card_IsEffectMonster(attacker->id);
        }

        if (apply != 0) {
            if (func_ov020_021bce70(player, gOv020_Battle.slot, 0x1392) != 0 &&
                    func_ov020_021c6c50(other, gOv020_Battle.otherSlot) == 1) {
                Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x1392, 1, 0);
            }
            if (func_ov020_021bce70(other, gOv020_Battle.otherSlot, 0x1392) != 0 &&
                    func_ov020_021c6c50(player, gOv020_Battle.slot) == 1) {
                Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x1392, 1, 0);
            }
        }
    }

    if (attacker->destroy == 0) {
        attacker->unk24 = 0;
    }
    if (target->destroy == 0) {
        target->unk24 = 0;
    }
    gOv020_Battle.damage[0].amount =
        gOv020_Battle.damage[0].amount > 0xffff ? 0xffff : gOv020_Battle.damage[0].amount;
    gOv020_Battle.damage[1].amount =
        gOv020_Battle.damage[1].amount > 0xffff ? 0xffff : gOv020_Battle.damage[1].amount;
}
