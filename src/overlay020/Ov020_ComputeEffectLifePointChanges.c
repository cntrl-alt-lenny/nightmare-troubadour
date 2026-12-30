typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    union {
        u8 byte;
        u16 half;
        struct {
            u32 unk0 : 17;
            u32 unk0_17 : 1;
            u32 unk0_18 : 14;
        } bits;
    } unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    int player;
    int other;
    int direct;
    u8 padC[0x1c - 0xc];
    int slot;
} Ov020Battle;

extern Unk_Player gOv020_HandCounts[];
extern Unk_Player gOv020_Duel_GraveCount[];
extern Unk_Player gOv020_RemovedCounts[];
extern Ov020Battle gOv020_Battle;
extern Ov020Node data_ov020_022821f4[];

extern int Ov020_CountMonsters(int player);
extern int Card_IsToken(int id);
extern int Card_IsMonster(int id);
extern int Card_GetAttack(int id);
extern int Ov020_CountSpellsAndTraps(int player);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CountFieldCardsIncludingBattle(int player);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetCopyCardId(int copy);
extern int Ov020_CountFaceUpMonstersOfAttribute(int player, int attribute);

void Ov020_ComputeEffectLifePointChanges(Ov020Effect *effect, int *changes) {
    int player = effect->player;
    int target = effect->unk8 & 1;

    changes[0] = changes[1] = 0;
    switch (effect->id) {
    case 0x10f8:
        changes[target] = 200;
        return;
    case 0x10f9:
        changes[target] = 500;
        return;
    case 0x10fa:
        changes[target] = 600;
        return;
    case 0x10fb:
        changes[target] = 800;
        return;
    case 0x10fc:
        changes[target] = 1000;
        return;
    case 0x12e8:
        changes[target] = 400;
        return;
    case 0x1459:
        changes[player] = 200;
        return;
    case 0x104c:
        changes[player] = 500;
        return;
    case 0x17a5:
        changes[player] = 700;
        return;
    case 0x1454:
        changes[player] = 800;
        return;
    case 0x12a2:
    case 0x1450:
    case 0x1451:
    case 0x1455:
    case 0x1467:
        changes[player] = 1000;
        return;
    case 0x151b:
        changes[player] = 4000;
        return;
    case 0x137a:
        changes[player] = (Ov020_CountMonsters(0) + Ov020_CountMonsters(1)) * 300;
        return;
    case 0x14e6:
        changes[player] = effect->unk8 * 1000;
        return;
    case 0x1757:
        changes[player] = Ov020_CountMonsters(player) * 400;
        return;
    case 0x1322:
    case 0x137b:
    case 0x16f5:
        changes[1 - player] = 1000;
        return;
    case 0x141f:
        changes[player] = 1000;
        changes[1 - player] = 1000;
        return;
    case 0x15e7:
        switch (effect->unkC) {
        case 1:
            changes[player] = 1200;
            break;
        case 2:
            changes[1 - player] = -800;
            break;
        }
        return;
    case 0x16a0:
        if (!Card_IsToken(effect->unkA) && Card_IsMonster(effect->unkA)) {
            changes[player] = Card_GetAttack(effect->unkA);
        }
        return;
    case 0x175a:
        changes[player] = effect->unkC;
        return;
    case 0x14ed:
    case 0x1506:
        changes[player] = effect->unk14.half;
        return;
    case 0x14f3:
    case 0x1793:
        changes[player] = 2000;
        return;
    case 0xfff:
        changes[1 - player] = -effect->unk8;
        return;
    case 0x1101:
        changes[1 - player] = -1000;
        changes[player] = -500;
        return;
    case 0x10b0:
        changes[1 - player] = -Ov020_CountSpellsAndTraps(1 - player) * 500;
        return;
    case 0x1627:
        changes[1 - player] = -400;
        return;
    case 0x10dd:
    case 0x11a6:
    case 0x1355:
    case 0x13a8:
    case 0x14b2:
    case 0x1525:
    case 0x1565:
    case 0x1586:
    case 0x1756:
    case 0x187b:
        changes[1 - player] = -500;
        return;
    case 0x1637:
        changes[1 - player] = -600;
        return;
    case 0x158c:
        changes[1 - player] = -700;
        return;
    case 0x144e:
    case 0x144f:
    case 0x1702:
    case 0x179b:
        changes[1 - player] = -800;
        return;
    case 0x10fd:
        changes[target] = -200;
        return;
    case 0x10fe:
        changes[target] = -500;
        return;
    case 0x10ff:
        changes[target] = -600;
        return;
    case 0x1100:
        changes[target] = -800;
        return;
    case 0x118a:
        changes[player] = -2000;
        return;
    case 0x13f0:
    case 0x13f3: {
        int owner = (u8)Ov020_GetEquippedSlot(effect->player, effect->slot);

        changes[owner] = -500;
        return;
    }
    case 0x11bc:
        changes[1 - player] = -1000;
        return;
    case 0x11c9:
        changes[1 - player] = 3000;
        return;
    case 0x11cf:
        changes[player] = -300;
        return;
    case 0x1190:
        changes[1 - player] = -1000;
        return;
    case 0x1460:
        changes[1 - player] = -1000;
        return;
    case 0x12e9:
        changes[target] = -300;
        return;
    case 0x1301:
        changes[1 - player] = Ov020_CountMonsters(1 - player) * -500;
        return;
    case 0x1307:
        changes[target] = gOv020_HandCounts[target & 1].unk0 * -200;
        return;
    case 0x161d:
        changes[1 - player] = gOv020_HandCounts[(1 - player) & 1].unk0 * -400;
        return;
    case 0x1421:
        if (effect->id == Ov020_GetSlot(effect->player, effect->slot)->id && effect->unk8 != 0) {
            changes[1 - player] = -500;
        }
        return;
    case 0x144b:
        changes[1 - player] = -1200;
        return;
    case 0x14e0:
        changes[1 - player] = -800;
        return;
    case 0x1578:
        changes[player] = -1000;
        return;
    case 0x159b:
        changes[1 - player] = effect->unk8 * -300;
        return;
    case 0x15ee:
        changes[1 - player] = effect->unkA * -1000;
        return;
    case 0x15f4:
        changes[1 - player] = (gOv020_HandCounts[(1 - player) & 1].unk0 + Ov020_CountFieldCardsIncludingBattle(1 - player)) * -200;
        return;
    case 0x129a:
        changes[1 - player] = -Ov020_GetSlotAttack(gOv020_Battle.player, gOv020_Battle.slot);
        return;
    case 0x1641:
        changes[1 - player] = -Card_GetAttack(Ov020_GetCopyCardId(effect->unk14.byte));
        return;
    case 0x16c5:
        changes[1 - player] = -1500;
        return;
    case 0x16cc:
        changes[1 - player] = -700;
        return;
    case 0x16dc:
        changes[1 - player] = -3000;
        return;
    case 0x16fa:
        changes[1 - player] = -1000;
        return;
    case 0x1794:
        changes[1 - player] = -2000;
        return;
    case 0x1804:
        changes[target] = -gOv020_Duel_GraveCount[target & 1].unk0 * 100;
        return;
    case 0x188b:
        changes[target] = -gOv020_RemovedCounts[target & 1].unk0 * 300;
        return;
    case 0x1761:
        changes[1 - player] = -500;
        changes[player] = 500;
        return;
    case 0x163f:
        changes[player] = effect->category == 1 ? 1000 : -2000;
        return;
    case 0x1767:
        changes[1 - player] = Ov020_CountFaceUpMonstersOfAttribute(player, 1) * -600;
        return;
    case 0x1770:
        changes[gOv020_Battle.player] = -1000;
        return;
    case 0x18d7:
        changes[effect->unk14.bits.unk0_17] = -1000;
        return;
    case 0x1802: {
        int index = Ov020_GetSlot(effect->player, effect->slot)->unk12;

        while (index != 0) {
            Ov020Node *node = &data_ov020_022821f4[index];

            index = node->unk6;
            if (node->unk2 == 1 && node->unk0 == effect->id) {
                u32 value = node->unk4;

                changes[value & 1] -= (value >> 1) * 500;
            }
        }
        return;
    }
    case 0x18d1:
        changes[1 - player] = -Card_GetAttack(Ov020_GetCopyCardId(effect->unk14.byte));
        return;
    }
}
