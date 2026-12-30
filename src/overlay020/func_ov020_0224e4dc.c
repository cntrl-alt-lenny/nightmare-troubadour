typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 unk6_0 : 3;
    u16 unk6_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    int unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
} Ov020Battle;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 4];
} UnkPlayer;

typedef int (*Ov020SlotFilter)(int player, int slot);

extern Ov020Battle gOv020_Battle;
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_0222bacc(Ov020Effect *effect);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int exclude, int allowFallback);
extern int func_ov020_022503c0(int player, u32 mask, int unk2);
extern int func_ov020_022502c0(int player, u32 mask);
extern int func_ov020_02250728(int player, u32 mask, Ov020SlotFilter filter);
extern int func_ov020_022507bc(Ov020Effect *effect, int player, int unk2, int unk3, int unk4);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_GetAttack(int id);
extern int func_ov020_0224fb3c(int player, int slot);
extern int func_ov020_0224fbe8(int player, int slot);
extern int Ov020_AiChooseRandomFittingTarget(Ov020Effect *effect, int player);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_022451dc(int player, int target, int arg2, int arg3, int arg4);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int func_ov020_022507fc(int player, u32 mask, int unk2, int unk3);
extern int func_ov020_0224fb88(int player, int slot);

int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card) {
    int mask = func_ov020_0222bacc(effect);
    int slot;

    if (mask == 0) {
        return 1;
    }

    switch (card) {
    case 0x1103:
    case 0x1243:
    case 0x14b2:
    case 0x14be:
    case 0x14eb:
        if (gOv020_Battle.player == 1 - effect->player) {
            if (Ov020_EffectFitsSlot(effect, gOv020_Battle.player, gOv020_Battle.slot) != 0) {
                Ov020_AddTarget(effect, gOv020_Battle.player, gOv020_Battle.slot);
                return 1;
            }
        } else {
            if (Ov020_EffectFitsSlot(effect, gOv020_Battle.other, gOv020_Battle.otherSlot) != 0) {
                Ov020_AddTarget(effect, gOv020_Battle.other, gOv020_Battle.otherSlot);
                return 1;
            }
        }
        break;
    case 0x1362:
    case 0x1420:
        if (Ov020_EffectFitsSlot(effect, effect->player, gOv020_Battle.otherSlot) != 0) {
            Ov020_AddTarget(effect, effect->player, gOv020_Battle.otherSlot);
            return 1;
        }
        break;
    case 0x10d3:
    case 0x13e9:
    case 0x1842: {
        int player = effect->player;

        switch (effect->id) {
        case 0x1237:
            if (data_ov020_0228104c[player & 1].lifePoints >
                data_ov020_0228104c[(1 - player) & 1].lifePoints) {
                player = 1 - player;
            }
            break;
        case 0x130d:
        case 0x130e:
        case 0x13e9:
        case 0x13ea:
        case 0x13f3:
        case 0x149d:
        case 0x1842:
            player = 1 - player;
            break;
        }
        slot = Ov020_AiPickEquipTarget(effect, player, -1, 1);
        if (slot >= 0) {
            Ov020_AddTarget(effect, player, slot);
            return 1;
        }
        player = 1 - player;
        slot = Ov020_AiPickEquipTarget(effect, player, -1, 1);
        if (slot >= 0) {
            Ov020_AddTarget(effect, player, slot);
            return 1;
        }
        break;
    }
    case 0xffa:
    case 0x1005:
    case 0x101e:
    case 0x1086:
    case 0x117b:
    case 0x119a:
    case 0x119b:
    case 0x1253:
    case 0x128d:
    case 0x128e:
    case 0x1298:
    case 0x12e6:
    case 0x12eb:
    case 0x12f8:
    case 0x132d:
    case 0x134b:
    case 0x134c:
    case 0x134d:
    case 0x137c:
    case 0x1388:
    case 0x142e:
    case 0x147e:
    case 0x14cb:
    case 0x152a:
    case 0x152b:
    case 0x156c:
    case 0x15a8:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x1617:
    case 0x161e:
    case 0x1718:
    case 0x174c:
    case 0x179a:
        slot = func_ov020_022503c0(1 - effect->player, mask, 1);
        if (slot >= 0) {
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        slot = func_ov020_022502c0(effect->player, mask);
        if (slot >= 0) {
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case 0x11c3:
    case 0x1227:
    case 0x1281:
    case 0x1284:
    case 0x12fc:
    case 0x1322:
    case 0x13b0:
    case 0x1466:
    case 0x1656:
    case 0x1685:
    case 0x16cb:
    case 0x1727:
    case 0x1844:
        slot = func_ov020_022503c0(1 - effect->player, mask, 0);
        if (slot >= 0) {
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        slot = func_ov020_022502c0(effect->player, mask);
        if (slot >= 0) {
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case 0x171a:
        slot = func_ov020_02250728(1 - effect->player, mask, func_ov020_0224fb3c);
        if (slot >= 0) {
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    case 0x1537:
        slot = func_ov020_02250728(effect->player, mask, func_ov020_0224fbe8);
        if (slot >= 0) {
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case 0x1280:
    case 0x128a:
    case 0x1391:
    case 0x13eb:
    case 0x1485:
    case 0x1487: {
        int player = 1 - effect->player;

        slot = func_ov020_022507bc(effect, player, 1, 1, -1);
        if (slot < 0) {
            player = 1 - player;
            slot = func_ov020_022507bc(effect, player, -1, -1, -1);
        }
        if (slot >= 0) {
            Ov020_AddTarget(effect, player, slot);
            return 1;
        }
        break;
    }
    case 0x17fc:
    case 0x1893: {
        int player = effect->player;

        slot = func_ov020_022507bc(effect, player, 1, 1, -1);
        if (slot < 0) {
            player = 1 - player;
            slot = func_ov020_022507bc(effect, player, -1, -1, -1);
        }
        if (slot >= 0) {
            Ov020_AddTarget(effect, player, slot);
            return 1;
        }
        break;
    }
    case 0x12bb: {
        int i;
        int bestAttack = -1;
        int bestSlot = -1;

        for (i = 0; i <= 4; i++) {
            int id = func_ov020_021ca8b8(1 - effect->player, i)->id;

            if (id != 0 && Ov020_EffectFitsSlot(effect, 1 - effect->player, i) != 0 &&
                Card_GetAttack(id) > bestAttack) {
                bestAttack = Card_GetAttack(id);
                bestSlot = i;
            }
        }
        if (bestSlot > -1) {
            Ov020_AddTarget(effect, 1 - effect->player, bestSlot);
            return 1;
        }
        break;
    }
    case 0x12f1:
    case 0x12f2:
    case 0x1329:
    case 0x132a:
    case 0x1330:
    case 0x1492: {
        int target;

        switch (effect->id) {
        case 0x12f1:
        case 0x1329:
        case 0x1492:
            target = gOv020_Battle.player == effect->player ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
            if (func_ov020_021ca8b8(effect->player, target)->unk8 == 0 &&
                Ov020_EffectFitsSlot(effect, effect->player, target) != 0) {
                Ov020_AddTarget(effect, effect->player, target);
                return 1;
            }
            return Ov020_AiChooseRandomFittingTarget(effect, effect->player);
        case 0x12f2:
        case 0x132a:
            target = gOv020_Battle.player == effect->player ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
            if (func_ov020_021ca8b8(effect->player, target)->unk8 != 0 &&
                Ov020_EffectFitsSlot(effect, effect->player, target) != 0) {
                Ov020_AddTarget(effect, effect->player, target);
                return 1;
            }
            return Ov020_AiChooseRandomFittingTarget(effect, effect->player);
        case 0x1330:
            target = gOv020_Battle.player == 1 - effect->player ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
            if (func_ov020_021ca8b8(1 - effect->player, target)->unk8 != 0 &&
                Ov020_EffectFitsSlot(effect, 1 - effect->player, target) != 0) {
                Ov020_AddTarget(effect, 1 - effect->player, target);
                return 1;
            }
            break;
        }
        break;
    }
    case 0x10e6:
    case 0x130a:
    case 0x1581: {
        int stats[6];
        int attack = 0;
        int i;

        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(effect->player, i)->id != 0 &&
                func_ov020_021ca8b8(effect->player, i)->unk8 == 0 &&
                attack <= Ov020_GetSlotAttack(effect->player, i)) {
                attack = Ov020_GetSlotAttack(effect->player, i);
            }
        }
        if (attack == 0) {
            attack = func_ov020_022451dc(effect->player, effect->player, -1, 1, 0);
        }
        effect->unk6_0 = 0;
        for (i = 0; i < 5; i++) {
            if (Ov020_EffectFitsSlot(effect, 1 - effect->player, i) == 0) {
                continue;
            }
            func_ov020_021c73f0(1 - effect->player, i, stats);
            if (func_ov020_021ca8b8(1 - effect->player, i)->unk8 == 0) {
                if (effect->id != 0x10e6 && stats[4] >= attack && stats[5] < attack) {
                    Ov020_AddTarget(effect, 1 - effect->player, i);
                    return 1;
                }
            } else {
                if (effect->id != 0x130a && stats[5] >= attack && stats[4] < attack) {
                    Ov020_AddTarget(effect, 1 - effect->player, i);
                    return 1;
                }
            }
        }
        break;
    }
    case 0x1326:
    case 0x13fe:
    case 0x148d:
        return Ov020_AiChooseRandomFittingTarget(effect, effect->player);
    case 0x138d:
    case 0x1475: {
        int player = 1 - effect->player;

        slot = func_ov020_022507bc(effect, player, 1, 0, -1);
        if (slot < 0) {
            player = 1 - player;
            slot = func_ov020_022507bc(effect, player, 1, 0, -1);
        }
        if (slot >= 0) {
            Ov020_AddTarget(effect, player, slot);
            return 1;
        }
        break;
    }
    case 0x146b:
        slot = func_ov020_022507bc(effect, 1 - effect->player, -1, 1, -1);
        if (slot >= 0) {
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    case 0x15b8:
        if (previous != 0 && previous->player != effect->player) {
            int i;

            for (i = 0; i < previous->targetCount; i++) {
                int location = Ov020_GetTargetSlot(previous, i);
                int player = (u8)location;
                int target = (u8)((u16)location >> 8);

                if (player == effect->player && target <= 4 &&
                    Ov020_EffectFitsSlot(effect, player, target) != 0) {
                    Ov020_AddTarget(effect, player, target);
                    return 1;
                }
            }
        }
        break;
    case 0x188a:
        slot = func_ov020_02250728(effect->player, mask, func_ov020_0224fb88);
        if (slot >= 0) {
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case 0x1538:
        if (previous != 0 && previous->targetCount == 1) {
            int location = Ov020_GetTargetSlot(previous, 0);
            int player = (u8)location;
            int target = (u8)((u16)location >> 8);

            if (Ov020_EffectFitsSlot(effect, player, target) != 0) {
                Ov020_AddTarget(effect, player, target);
                return 1;
            }
        }
        if (effect->unk2_6 == 0x12 && gOv020_Battle.player == 1 - effect->player &&
            Ov020_EffectFitsSlot(effect, gOv020_Battle.player, gOv020_Battle.slot) != 0) {
            Ov020_AddTarget(effect, gOv020_Battle.player, gOv020_Battle.slot);
            return 1;
        }
        /* fall through */
    case 0x1694:
        slot = func_ov020_02250728(effect->player, mask, func_ov020_0224fb88);
        if (slot >= 0) {
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        slot = func_ov020_022507fc(1 - effect->player, mask, 1, 0);
        if (slot >= 0) {
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    }
    return Ov020_AiChooseRandomFittingTarget(effect, 1 - (effect->player ^ effect->unk2_14));
}
